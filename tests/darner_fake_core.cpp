// A stand-in for vicex_core.dll, for darner_loader_test: it does what the
// loader asks and writes down how it was asked, in <mods>\vicex\calls.txt.
#include <windows.h>

#include <string>

namespace {

std::wstring g_calls;

void Append(const std::wstring& line) {
    if (g_calls.empty()) return;
    const HANDLE file = CreateFileW(g_calls.c_str(), FILE_APPEND_DATA, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
                                    OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) return;
    const std::wstring text = line + L"\n";
    DWORD written = 0;
    WriteFile(file, text.data(), static_cast<DWORD>(text.size() * sizeof(wchar_t)), &written, nullptr);
    CloseHandle(file);
}

std::wstring OwnPath() {
    HMODULE self = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&OwnPath), &self);
    wchar_t path[MAX_PATH] = {};
    GetModuleFileNameW(self, path, MAX_PATH);
    return path;
}

}  // namespace

extern "C" __declspec(dllexport) int ws_start(const wchar_t* modsFolder) {
    g_calls = std::wstring(modsFolder) + L"\\vicex\\calls.txt";
    Append(L"start|" + std::wstring(modsFolder) + L"|" + OwnPath());
    return 1;
}

extern "C" __declspec(dllexport) void ws_stop() { Append(L"stop"); }
