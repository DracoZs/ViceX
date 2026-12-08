#include "launcher/WinHttp.h"

#include <windows.h>
#include <winhttp.h>

#include <fstream>
#include <memory>
#include <vector>

#pragma comment(lib, "winhttp.lib")

namespace vicex::launcher {

namespace {

std::wstring Wide(const std::string& text) {
    if (text.empty()) return {};
    const int n = MultiByteToWideChar(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), nullptr, 0);
    std::wstring w(static_cast<std::size_t>(n), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), w.data(), n);
    return w;
}

struct Handle {
    HINTERNET h = nullptr;
    explicit Handle(HINTERNET handle = nullptr) : h(handle) {}
    ~Handle() {
        if (h != nullptr) WinHttpCloseHandle(h);
    }
    Handle(const Handle&) = delete;
    Handle& operator=(const Handle&) = delete;
};

bool IsOffline(DWORD error) {
    switch (error) {
        case ERROR_WINHTTP_NAME_NOT_RESOLVED:
        case ERROR_WINHTTP_CANNOT_CONNECT:
        case ERROR_WINHTTP_CONNECTION_ERROR:
        case ERROR_WINHTTP_TIMEOUT:
            return true;
        default:
            return false;
    }
}

std::string ErrorText(DWORD error) {
    switch (error) {
        case ERROR_WINHTTP_NAME_NOT_RESOLVED: return "GTA Hub's address couldn't be found (no internet?)";
        case ERROR_WINHTTP_CANNOT_CONNECT: return "couldn't connect to GTA Hub";
        case ERROR_WINHTTP_CONNECTION_ERROR: return "the connection to GTA Hub broke off";
        case ERROR_WINHTTP_TIMEOUT: return "GTA Hub took too long to answer";
        case ERROR_WINHTTP_SECURE_FAILURE: return "GTA Hub's secure connection didn't check out";
        default: return "network error " + std::to_string(error);
    }
}

// An open request, sent, with its answer's headers read.
struct Request {
    std::unique_ptr<Handle> connection;
    std::unique_ptr<Handle> request;
    int status = 0;
    std::uint64_t length = 0;  // Content-Length, 0 if unknown
    DWORD error = 0;
};

Request Open(HINTERNET session, const std::string& url, std::uint64_t rangeFrom) {
    Request r;
    const std::wstring wide = Wide(url);
    URL_COMPONENTS parts{};
    parts.dwStructSize = sizeof(parts);
    wchar_t host[256] = {};
    wchar_t path[2048] = {};
    parts.lpszHostName = host;
    parts.dwHostNameLength = 256;
    parts.lpszUrlPath = path;
    parts.dwUrlPathLength = 2048;
    if (!WinHttpCrackUrl(wide.c_str(), 0, 0, &parts)) {
        r.error = GetLastError();
        return r;
    }
    const bool secure = parts.nScheme == INTERNET_SCHEME_HTTPS;
#ifndef VICEX_TEST_ENDPOINTS
    // Builds for players only ever talk HTTPS (the test stand-in is plain HTTP on 127.0.0.1).
    if (!secure) {
        r.error = ERROR_WINHTTP_UNRECOGNIZED_SCHEME;
        return r;
    }
#endif
    r.connection = std::make_unique<Handle>(WinHttpConnect(session, host, parts.nPort, 0));
    if (r.connection->h == nullptr) {
        r.error = GetLastError();
        return r;
    }
    r.request = std::make_unique<Handle>(WinHttpOpenRequest(r.connection->h, L"GET", path, nullptr, WINHTTP_NO_REFERER,
                                                            WINHTTP_DEFAULT_ACCEPT_TYPES,
                                                            secure ? WINHTTP_FLAG_SECURE : 0));
    if (r.request->h == nullptr) {
        r.error = GetLastError();
        return r;
    }
    // Never follow a redirect from HTTPS down to HTTP.
    DWORD policy = WINHTTP_OPTION_REDIRECT_POLICY_DISALLOW_HTTPS_TO_HTTP;
    WinHttpSetOption(r.request->h, WINHTTP_OPTION_REDIRECT_POLICY, &policy, sizeof(policy));
    std::wstring headers = L"Accept: application/json, application/octet-stream\r\n";
    if (rangeFrom > 0) headers += L"Range: bytes=" + std::to_wstring(rangeFrom) + L"-\r\n";
    if (!WinHttpSendRequest(r.request->h, headers.c_str(), static_cast<DWORD>(-1L), WINHTTP_NO_REQUEST_DATA, 0, 0, 0) ||
        !WinHttpReceiveResponse(r.request->h, nullptr)) {
        r.error = GetLastError();
        return r;
    }
    DWORD status = 0;
    DWORD size = sizeof(status);
    WinHttpQueryHeaders(r.request->h, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, WINHTTP_HEADER_NAME_BY_INDEX,
                        &status, &size, WINHTTP_NO_HEADER_INDEX);
    r.status = static_cast<int>(status);
    wchar_t lengthText[32] = {};
    size = sizeof(lengthText);
    if (WinHttpQueryHeaders(r.request->h, WINHTTP_QUERY_CONTENT_LENGTH, WINHTTP_HEADER_NAME_BY_INDEX, lengthText, &size,
                            WINHTTP_NO_HEADER_INDEX)) {
        r.length = _wcstoui64(lengthText, nullptr, 10);
    }
    return r;
}

}  // namespace

WinHttp::WinHttp(std::string userAgent) {
    session_ = WinHttpOpen(Wide(userAgent).c_str(), WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY, WINHTTP_NO_PROXY_NAME,
                           WINHTTP_NO_PROXY_BYPASS, 0);
    if (session_ == nullptr) {  // before Windows 8.1
        session_ = WinHttpOpen(Wide(userAgent).c_str(), WINHTTP_ACCESS_TYPE_DEFAULT_PROXY, WINHTTP_NO_PROXY_NAME,
                               WINHTTP_NO_PROXY_BYPASS, 0);
    }
    if (session_ != nullptr) {
        // Resolve, connect, send, receive: seconds each.
        WinHttpSetTimeouts(static_cast<HINTERNET>(session_), 10000, 10000, 15000, 30000);
        DWORD protocols = WINHTTP_FLAG_SECURE_PROTOCOL_TLS1_2;
#ifdef WINHTTP_FLAG_SECURE_PROTOCOL_TLS1_3
        protocols |= WINHTTP_FLAG_SECURE_PROTOCOL_TLS1_3;
#endif
        if (!WinHttpSetOption(static_cast<HINTERNET>(session_), WINHTTP_OPTION_SECURE_PROTOCOLS, &protocols,
                              sizeof(protocols))) {
            protocols = WINHTTP_FLAG_SECURE_PROTOCOL_TLS1_2;
            WinHttpSetOption(static_cast<HINTERNET>(session_), WINHTTP_OPTION_SECURE_PROTOCOLS, &protocols,
                             sizeof(protocols));
        }
    }
}

WinHttp::~WinHttp() {
    if (session_ != nullptr) WinHttpCloseHandle(static_cast<HINTERNET>(session_));
}

HttpResponse WinHttp::Get(const std::string& url, std::uint64_t limit) {
    HttpResponse out;
    if (session_ == nullptr) {
        out.error = "WinHTTP isn't available";
        return out;
    }
    Request r = Open(static_cast<HINTERNET>(session_), url, 0);
    if (r.error != 0) {
        out.offline = IsOffline(r.error);
        out.error = ErrorText(r.error);
        return out;
    }
    out.status = r.status;
    if (r.length > limit) {
        out.status = 0;
        out.error = "the answer is bigger than expected";
        return out;
    }
    std::vector<char> buffer(65536);
    while (true) {
        DWORD read = 0;
        if (!WinHttpReadData(r.request->h, buffer.data(), static_cast<DWORD>(buffer.size()), &read)) {
            const DWORD e = GetLastError();
            out.status = 0;
            out.offline = IsOffline(e);
            out.error = ErrorText(e);
            return out;
        }
        if (read == 0) break;
        if (out.body.size() + read > limit) {
            out.status = 0;
            out.error = "the answer is bigger than expected";
            return out;
        }
        out.body.append(buffer.data(), read);
    }
    return out;
}

DownloadResult WinHttp::Download(const std::string& url, const std::filesystem::path& file, std::uint64_t limit,
                                 const Progress& progress) {
    DownloadResult out;
    if (session_ == nullptr) {
        out.error = "WinHTTP isn't available";
        return out;
    }
    std::error_code ec;
    std::filesystem::create_directories(file.parent_path(), ec);
    std::filesystem::path part = file;
    part += ".part";
    std::uint64_t have = std::filesystem::exists(part, ec) ? std::filesystem::file_size(part, ec) : 0;
    if (ec || have > limit) have = 0;

    Request r = Open(static_cast<HINTERNET>(session_), url, have);
    if (r.error != 0) {
        out.offline = IsOffline(r.error);
        out.error = ErrorText(r.error);
        return out;
    }
    out.status = r.status;
    if (r.status == 200) {
        have = 0;  // the server sent all of it: start over
    } else if (r.status == 206 && have > 0) {
        // resumed
    } else if (r.status == 416 && have > 0) {
        // The part file is already whole (or wrong): start over next time.
        std::filesystem::remove(part, ec);
        out.error = "the partial download didn't fit; it'll start over";
        return out;
    } else {
        out.error = "GTA Hub answered " + std::to_string(r.status);
        return out;
    }
    const std::uint64_t total = r.length == 0 ? 0 : have + r.length;
    if (total > limit) {
        out.error = "the file is bigger than any ViceX release";
        return out;
    }
    std::ofstream stream(part, std::ios::binary | (have > 0 ? std::ios::app : std::ios::trunc));
    if (!stream) {
        out.error = "couldn't write " + part.u8string();
        return out;
    }
    std::vector<char> buffer(256 * 1024);
    std::uint64_t done = have;
    if (progress && !progress(done, total)) {
        out.cancelled = true;
        return out;
    }
    while (true) {
        DWORD read = 0;
        if (!WinHttpReadData(r.request->h, buffer.data(), static_cast<DWORD>(buffer.size()), &read)) {
            const DWORD e = GetLastError();
            out.offline = IsOffline(e);
            out.error = ErrorText(e);
            return out;  // the part file stays, for the next try to resume
        }
        if (read == 0) break;
        done += read;
        if (done > limit) {
            stream.close();
            std::filesystem::remove(part, ec);
            out.error = "the file is bigger than any ViceX release";
            return out;
        }
        stream.write(buffer.data(), read);
        if (!stream) {
            out.error = "couldn't write the download (disk full?)";
            return out;
        }
        if (progress && !progress(done, total)) {
            out.cancelled = true;
            return out;
        }
    }
    stream.close();
    if (total != 0 && done != total) {
        out.error = "the download ended early";
        return out;
    }
    std::filesystem::remove(file, ec);
    std::filesystem::rename(part, file, ec);
    if (ec) {
        out.error = "couldn't finish the download file";
        return out;
    }
    out.ok = true;
    return out;
}

}  // namespace vicex::launcher
