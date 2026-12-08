#include "gta6/Watch.h"

#include <windows.h>
#include <tlhelp32.h>

#include <algorithm>
#include <cctype>
#include <chrono>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <map>
#include <sstream>

namespace vicex::gta6 {
namespace {

namespace fs = std::filesystem;

constexpr int kSlots = 4;
constexpr int kMaxHits = 50;
constexpr std::uint32_t kRecords = kSlots * kMaxHits + 8;
constexpr int kStackWords = 24;
constexpr std::uint64_t kEnableBits = 0xFF;  // DR7's local and global enables, L0..G3

struct HitRecord {
    std::atomic<bool> ready{false};
    DWORD thread = 0;
    int slot = 0;
    std::uint32_t hit = 0;  // 1 for the watch's first
    bool valueRead = false;
    std::uint64_t value = 0;
    std::uint64_t rip = 0;
    std::uint64_t regs[16] = {};
    std::uint64_t stack[kStackWords] = {};
};

// What the exception handler works from. One Watcher at a time.
struct State {
    std::atomic<bool> armed{false};
    std::atomic<unsigned> enabled{0};
    std::atomic<std::uint32_t> limit{10};
    std::uint64_t address[kSlots] = {};
    std::uint8_t length[kSlots] = {};
    bool reads[kSlots] = {};
    std::atomic<std::uint32_t> slotHits[kSlots] = {};
    std::atomic<std::uint32_t> reserved{0};
    HitRecord records[kRecords];
};
State g_state;

// Copies size bytes, or leaves zeros if they can't be read. A plain function,
// so it can catch the fault.
bool CopySafely(void* to, const void* from, std::size_t size) {
    __try {
        std::memcpy(to, from, size);
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        std::memset(to, 0, size);
        return false;
    }
}

void Record(const CONTEXT& c, int slot, std::uint32_t hit) {
    const std::uint32_t index = g_state.reserved.fetch_add(1);
    if (index >= kRecords) return;
    HitRecord& r = g_state.records[index];
    r.thread = GetCurrentThreadId();
    r.slot = slot;
    r.hit = hit;
    r.rip = c.Rip;
    const std::uint64_t regs[16] = {c.Rax, c.Rcx, c.Rdx, c.Rbx, c.Rsp, c.Rbp, c.Rsi, c.Rdi,
                                    c.R8,  c.R9,  c.R10, c.R11, c.R12, c.R13, c.R14, c.R15};
    std::memcpy(r.regs, regs, sizeof(regs));
    CopySafely(r.stack, reinterpret_cast<const void*>(c.Rsp), sizeof(r.stack));
    r.value = 0;
    r.valueRead = false;
    // Reading an address watched for reads would stop this thread again.
    if (!g_state.reads[slot]) {
        r.valueRead = CopySafely(&r.value, reinterpret_cast<const void*>(g_state.address[slot]), g_state.length[slot]);
    }
    r.ready.store(true, std::memory_order_release);
}

// Runs on the game's thread that touched a watched address, right after it did.
LONG CALLBACK OnException(EXCEPTION_POINTERS* info) {
    if (info->ExceptionRecord->ExceptionCode != EXCEPTION_SINGLE_STEP) return EXCEPTION_CONTINUE_SEARCH;
    CONTEXT& c = *info->ContextRecord;
    const unsigned fired = static_cast<unsigned>(c.Dr6 & 0xF);
    if (fired == 0) return EXCEPTION_CONTINUE_SEARCH;  // a single step, not a watchpoint
    if (!g_state.armed.load(std::memory_order_acquire)) {
        // Turned off while this thread was stopping: off on it too.
        c.Dr7 &= ~kEnableBits;
        c.Dr6 = 0;
        return EXCEPTION_CONTINUE_EXECUTION;
    }
    const unsigned enabled = g_state.enabled.load();
    const std::uint32_t limit = g_state.limit.load();
    for (int slot = 0; slot < kSlots; ++slot) {
        if ((fired & (1u << slot)) == 0) continue;
        const std::uint64_t slotBits = std::uint64_t{3} << (slot * 2);
        if ((enabled & (1u << slot)) == 0) {
            c.Dr7 &= ~slotBits;
            continue;
        }
        const std::uint32_t n = g_state.slotHits[slot].fetch_add(1);
        if (n < limit) Record(c, slot, n + 1);
        if (n + 1 >= limit) c.Dr7 &= ~slotBits;  // used up: off on this thread now, on the rest soon
    }
    c.Dr6 = 0;
    return EXCEPTION_CONTINUE_EXECUTION;
}

std::vector<DWORD> ProcessThreads() {
    std::vector<DWORD> out;
    const HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
    if (snapshot == INVALID_HANDLE_VALUE) return out;
    THREADENTRY32 entry{};
    entry.dwSize = sizeof(entry);
    const DWORD self = GetCurrentProcessId();
    for (BOOL more = Thread32First(snapshot, &entry); more; more = Thread32Next(snapshot, &entry)) {
        if (entry.th32OwnerProcessID == self) out.push_back(entry.th32ThreadID);
    }
    CloseHandle(snapshot);
    return out;
}

// Sets a thread's debug registers. The thread is stopped only for the two
// calls into Windows, which take no locks a stopped thread could hold.
bool SetDebugRegisters(DWORD threadId, const std::uint64_t (&address)[kSlots], std::uint64_t dr7) {
    const HANDLE thread = OpenThread(THREAD_GET_CONTEXT | THREAD_SET_CONTEXT | THREAD_SUSPEND_RESUME, FALSE, threadId);
    if (thread == nullptr) return false;
    bool ok = false;
    if (SuspendThread(thread) != static_cast<DWORD>(-1)) {
        CONTEXT c{};
        c.ContextFlags = CONTEXT_DEBUG_REGISTERS;
        if (GetThreadContext(thread, &c)) {
            c.Dr0 = address[0];
            c.Dr1 = address[1];
            c.Dr2 = address[2];
            c.Dr3 = address[3];
            c.Dr6 = 0;
            c.Dr7 = (c.Dr7 & ~(kEnableBits | 0xFFFF0000ull)) | dr7;
            ok = SetThreadContext(thread, &c) != FALSE;
        }
        ResumeThread(thread);
    }
    CloseHandle(thread);
    return ok;
}

std::string Hex(std::uint64_t value) {
    char text[24];
    std::snprintf(text, sizeof(text), "0x%llx", static_cast<unsigned long long>(value));
    return text;
}

std::string Lower(std::string text) {
    for (auto& ch : text) ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    return text;
}

std::string Now() {
    SYSTEMTIME t{};
    GetLocalTime(&t);
    char text[16];
    std::snprintf(text, sizeof(text), "%02u:%02u:%02u", t.wHour, t.wMinute, t.wSecond);
    return text;
}

std::string Describe(const WatchSpec& w, std::uint64_t at, const GameImage& image) {
    std::string text = w.inImage ? "rva " + Hex(w.address) : Hex(at);
    if (!w.inImage && image.base != 0 && at >= image.base && at < image.base + image.size) {
        text += " (rva " + Hex(at - image.base) + ")";
    }
    return text + (w.reads ? ", reads and writes, " : ", writes, ") + std::to_string(w.length) + " bytes";
}

}  // namespace

WatchFile ParseWatchFile(const std::string& text) {
    WatchFile out;
    std::istringstream lines(text);
    std::string line;
    int number = 0;
    while (std::getline(lines, line)) {
        ++number;
        const auto hash = line.find('#');
        if (hash != std::string::npos) line.erase(hash);
        std::istringstream words(line);
        std::string kind;
        if (!(words >> kind)) continue;
        kind = Lower(kind);
        const auto error = [&](const std::string& what) {
            out.errors.push_back("line " + std::to_string(number) + ": " + what);
        };
        std::string extra;
        if (kind == "hits") {
            int hits = 0;
            if (!(words >> hits) || (words >> extra) || hits < 1 || hits > kMaxHits) {
                error("hits takes a number from 1 to " + std::to_string(kMaxHits));
                continue;
            }
            out.hits = hits;
            continue;
        }
        if (kind != "rva" && kind != "abs") {
            error("a line starts with rva, abs or hits");
            continue;
        }
        std::string addressText, access, lengthText;
        if (!(words >> addressText >> access >> lengthText) || (words >> extra)) {
            error("a watch is: rva|abs <address> write|access <1|2|4|8>");
            continue;
        }
        WatchSpec w;
        w.inImage = kind == "rva";
        try {
            std::size_t used = 0;
            w.address = std::stoull(addressText, &used, 0);
            if (used != addressText.size()) throw std::invalid_argument(addressText);
        } catch (const std::exception&) {
            error("can't read the address " + addressText);
            continue;
        }
        access = Lower(access);
        if (access != "write" && access != "access") {
            error("write or access, not " + access);
            continue;
        }
        w.reads = access == "access";
        if (lengthText != "1" && lengthText != "2" && lengthText != "4" && lengthText != "8") {
            error("the length is 1, 2, 4 or 8");
            continue;
        }
        w.length = static_cast<std::uint8_t>(lengthText[0] - '0');
        if (w.address % w.length != 0) {
            error("the address must be a multiple of the length");
            continue;
        }
        if (out.watches.size() == kSlots) {
            error("the processor has room for four watches");
            continue;
        }
        out.watches.push_back(w);
    }
    return out;
}

std::uint64_t Dr7For(const std::vector<WatchSpec>& watches, unsigned enabled) {
    std::uint64_t dr7 = 0;
    for (std::size_t i = 0; i < watches.size() && i < static_cast<std::size_t>(kSlots); ++i) {
        if ((enabled & (1u << i)) == 0) continue;
        const std::uint64_t rw = watches[i].reads ? 3 : 1;  // 01 writes, 11 reads and writes
        std::uint64_t len = 3;                               // 4 bytes
        if (watches[i].length == 1) len = 0;
        if (watches[i].length == 2) len = 1;
        if (watches[i].length == 8) len = 2;
        dr7 |= std::uint64_t{1} << (i * 2);  // local enable
        dr7 |= (rw | (len << 2)) << (16 + i * 4);
    }
    return dr7;
}

Watcher::Watcher(std::filesystem::path dataFolder, GameImage image, int pollMs)
    : dataFolder_(std::move(dataFolder)), image_(image), pollMs_(pollMs) {
    handler_ = AddVectoredExceptionHandler(1, OnException);
    thread_ = std::thread([this] { Run(); });
}

Watcher::~Watcher() {
    stop_ = true;
    if (thread_.joinable()) thread_.join();
    // Run turned every watch off before it returned.
    if (handler_ != nullptr) RemoveVectoredExceptionHandler(handler_);
}

void Watcher::Run() {
    const fs::path file = dataFolder_ / "watch.txt";
    std::ofstream log(dataFolder_ / "watch.log", std::ios::app);
    const auto write = [&](const std::string& line) {
        log << line << '\n';
        log.flush();
    };
    const DWORD self = GetCurrentThreadId();

    WatchFile config;
    std::uint64_t addresses[kSlots] = {};
    unsigned enabled = 0;
    std::uint64_t dr7 = 0;
    std::map<DWORD, std::uint64_t> armedWith;  // thread -> the DR7 it was given
    std::uint32_t drained = 0;

    const auto drain = [&] {
        const std::uint32_t reserved = std::min(g_state.reserved.load(), kRecords);
        static const char* const kNames[16] = {"rax", "rcx", "rdx", "rbx", "rsp", "rbp", "rsi", "rdi",
                                               "r8",  "r9",  "r10", "r11", "r12", "r13", "r14", "r15"};
        const auto annotate = [&](std::uint64_t v) {
            if (image_.base != 0 && v >= image_.base && v < image_.base + image_.size) return " =rva " + Hex(v - image_.base);
            return std::string();
        };
        while (drained < reserved && g_state.records[drained].ready.load(std::memory_order_acquire)) {
            const HitRecord& r = g_state.records[drained++];
            const auto& w = config.watches[static_cast<std::size_t>(r.slot)];
            std::string head = Now() + " watch " + std::to_string(r.slot + 1) + " hit " + std::to_string(r.hit) + "/" +
                               std::to_string(config.hits) + " (" + Describe(w, addresses[r.slot], image_) +
                               "), thread " + std::to_string(r.thread);
            if (r.valueRead) {
                head += ", now " + Hex(r.value);
                float f[2] = {};
                if (w.length == 4 || w.length == 8) std::memcpy(f, &r.value, w.length);
                if (w.length == 4) head += " (" + std::to_string(f[0]) + ")";
                if (w.length == 8) head += " (" + std::to_string(f[0]) + ", " + std::to_string(f[1]) + ")";
            }
            write(head);
            write("  stopped after " + Hex(r.rip) + annotate(r.rip));
            for (int row = 0; row < 4; ++row) {
                std::string line = " ";
                for (int k = row * 4; k < row * 4 + 4; ++k) line += " " + std::string(kNames[k]) + " " + Hex(r.regs[k]) + annotate(r.regs[k]);
                write(line);
            }
            for (int row = 0; row < kStackWords / 4; ++row) {
                std::string line = "  stack +" + Hex(static_cast<std::uint64_t>(row) * 32) + ":";
                for (int k = row * 4; k < row * 4 + 4; ++k) line += " " + Hex(r.stack[k]) + annotate(r.stack[k]);
                write(line);
            }
            logged_.fetch_add(1);
        }
    };
    // Every thread we armed back to no watches. Twice: a thread that was
    // stopping at a watch while we did it comes back with its old registers.
    const auto turnOff = [&] {
        g_state.armed = false;
        const std::uint64_t none[kSlots] = {};
        for (int pass = 0; pass < 2; ++pass) {
            for (const auto& [thread, given] : armedWith) {
                if (given != 0) SetDebugRegisters(thread, none, 0);
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
        armedWith.clear();
        drain();
        for (std::uint32_t i = 0; i < kRecords; ++i) g_state.records[i].ready = false;
        for (auto& hits : g_state.slotHits) hits = 0;
        g_state.reserved = 0;
        drained = 0;
    };

    bool haveFile = false;
    fs::file_time_type seenTime{};
    std::uintmax_t seenSize = 0;
    while (!stop_) {
        // watch.txt, again when it changes.
        std::error_code error;
        const bool exists = fs::exists(file, error);
        const auto time = exists ? fs::last_write_time(file, error) : fs::file_time_type{};
        const auto size = exists ? fs::file_size(file, error) : 0;
        if (exists != haveFile || time != seenTime || size != seenSize) {
            haveFile = exists;
            seenTime = time;
            seenSize = size;
            turnOff();
            config = {};
            if (exists) {
                std::ifstream in(file);
                std::stringstream text;
                text << in.rdbuf();
                config = ParseWatchFile(text.str());
            }
            for (const auto& e : config.errors) write(Now() + " watch.txt " + e);
            enabled = 0;
            for (std::size_t i = 0; i < config.watches.size(); ++i) {
                const auto& w = config.watches[i];
                if (w.inImage && (image_.base == 0 || w.address >= image_.size)) {
                    write(Now() + " watch " + std::to_string(i + 1) + ": rva " + Hex(w.address) + " isn't in the game's image");
                    continue;
                }
                addresses[i] = w.inImage ? image_.base + w.address : w.address;
                g_state.address[i] = addresses[i];
                g_state.length[i] = w.length;
                g_state.reads[i] = w.reads;
                enabled |= 1u << i;
                write(Now() + " watching " + std::to_string(i + 1) + ": " + Describe(w, addresses[i], image_) + ", " +
                      std::to_string(config.hits) + " hits");
            }
            for (std::size_t i = config.watches.size(); i < static_cast<std::size_t>(kSlots); ++i) addresses[i] = 0;
            g_state.limit = static_cast<std::uint32_t>(config.hits);
            g_state.enabled = enabled;
            dr7 = Dr7For(config.watches, enabled);
            g_state.armed = enabled != 0;
        }

        // Watches that have logged all their hits go off.
        for (int slot = 0; slot < kSlots; ++slot) {
            if ((enabled & (1u << slot)) == 0) continue;
            if (g_state.slotHits[slot].load() < static_cast<std::uint32_t>(config.hits)) continue;
            enabled &= ~(1u << slot);
            g_state.enabled = enabled;
            dr7 = Dr7For(config.watches, enabled);
            drain();
            write(Now() + " watch " + std::to_string(slot + 1) + ": " + std::to_string(config.hits) + " hits, turned off");
        }

        // Every thread, new ones too, gets the registers it should have.
        std::map<DWORD, std::uint64_t> still;
        for (const DWORD thread : ProcessThreads()) {
            if (thread == self) continue;
            const auto it = armedWith.find(thread);
            const std::uint64_t had = it == armedWith.end() ? 0 : it->second;
            if (had != dr7 && !SetDebugRegisters(thread, addresses, dr7)) continue;
            still[thread] = dr7;
        }
        armedWith.swap(still);

        drain();
        for (int waited = 0; waited < pollMs_ && !stop_; waited += 10) {
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
    }
    turnOff();
}

}  // namespace vicex::gta6
