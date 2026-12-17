#include "password.hpp"
#include "page.hpp"
#include "generator.hpp"

#include <algorithm>
#include <cctype>
#include <iostream>
#include <string>

#ifdef _WIN32
#include <winsock2.h>
using Socket = SOCKET;
constexpr Socket badSocket = INVALID_SOCKET;
void closeSocket(Socket s) { closesocket(s); }
#else
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
using Socket = int;
constexpr Socket badSocket = -1;
void closeSocket(Socket s) { close(s); }
#endif

namespace {
std::string quote(const std::string& text) {
    std::string out = "\"";
    for (unsigned char c : text) {
        if (c == '"' || c == '\\') { out += '\\'; out += static_cast<char>(c); }
        else if (c == '\n') out += "\\n";
        else if (c < 32) out += '?';
        else out += static_cast<char>(c);
    }
    return out + '"';
}

std::string toJson(const PasswordResult& result) {
    std::string out = "{\"score\":" + std::to_string(result.score) +
        ",\"supported\":" + (result.supported ? "true" : "false") +
        ",\"level\":" + quote(result.level) + ",\"types\":[";
    const bool types[] = {result.lower, result.upper, result.digit, result.special};
    for (int i = 0; i < 4; ++i) {
        if (i) out += ',';
        out += types[i] ? "true" : "false";
    }
    out += "],\"pattern\":";
    out += result.pattern ? "true" : "false";
    out += ",\"tips\":[";
    for (std::size_t i = 0; i < result.tips.size(); ++i) {
        if (i) out += ',';
        out += quote(result.tips[i]);
    }
    return out + "]}";
}

bool sendAll(Socket client, const std::string& data) {
    std::size_t sent = 0;
    while (sent < data.size()) {
#ifdef _WIN32
        const int flags = 0;
#else
        const int flags = MSG_NOSIGNAL;
#endif
        const int count = static_cast<int>(send(client, data.data() + sent,
            static_cast<int>(data.size() - sent), flags));
        if (count <= 0) return false;
        sent += static_cast<std::size_t>(count);
    }
    return true;
}

void respond(Socket client, const std::string& status, const std::string& body,
             const std::string& type = "text/plain; charset=utf-8") {
    sendAll(client, "HTTP/1.1 " + status + "\r\nContent-Type: " + type +
        "\r\nContent-Length: " + std::to_string(body.size()) +
        "\r\nCache-Control: no-store\r\nX-Content-Type-Options: nosniff"
        "\r\nX-Frame-Options: DENY\r\nConnection: close\r\n\r\n" + body);
}

void handle(Socket client) {
#ifdef _WIN32
    DWORD timeout = 3000;
    setsockopt(client, SOL_SOCKET, SO_RCVTIMEO, reinterpret_cast<const char*>(&timeout), sizeof(timeout));
    setsockopt(client, SOL_SOCKET, SO_SNDTIMEO, reinterpret_cast<const char*>(&timeout), sizeof(timeout));
#else
    timeval timeout{3, 0};
    setsockopt(client, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));
    setsockopt(client, SOL_SOCKET, SO_SNDTIMEO, &timeout, sizeof(timeout));
#endif
    std::string request;
    char buffer[2048];
    std::size_t end;
    while ((end = request.find("\r\n\r\n")) == std::string::npos) {
        const int count = static_cast<int>(recv(client, buffer, sizeof(buffer), 0));
        if (count <= 0) return;
        request.append(buffer, static_cast<std::size_t>(count));
        if (request.size() > 8192) {
            respond(client, "413 Payload Too Large", "Request too large"); return;
        }
    }
    const auto lineEnd = request.find("\r\n");
    const std::string firstLine = request.substr(0, lineEnd);
    std::string headers = request.substr(lineEnd + 2, end - lineEnd - 2);
    std::transform(headers.begin(), headers.end(), headers.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    // Ограничиваем Host: сервер предназначен только для localhost.
    headers = "\r\n" + headers + "\r\n";
    if (headers.find("\r\nhost: 127.0.0.1:8080\r\n") == std::string::npos &&
        headers.find("\r\nhost: localhost:8080\r\n") == std::string::npos) {
        respond(client, "403 Forbidden", "Open http://127.0.0.1:8080"); return;
    }
    if (firstLine == "GET / HTTP/1.1") {
        respond(client, "200 OK", PAGE, "text/html; charset=utf-8"); return;
    }
    if (firstLine != "POST /check HTTP/1.1" && firstLine != "POST /generate HTTP/1.1") {
        respond(client, "404 Not Found", "Not found"); return;
    }
    // Браузер добавляет этот заголовок только запросу нашей страницы.
    // CORS не включаем: посторонние страницы не смогут прочитать ответ.
    if (headers.find("\r\nx-password-checker: 1\r\n") == std::string::npos) {
        respond(client, "403 Forbidden", "Use the application page"); return;
    }
    const std::string key = "\r\ncontent-length:";
    const auto position = headers.find(key);
    if (position == std::string::npos || headers.find("\r\ntransfer-encoding:") != std::string::npos) {
        respond(client, "400 Bad Request", "Content-Length required"); return;
    }
    std::size_t length = 0;
    try {
        const auto start = position + key.size();
        const auto finish = headers.find("\r\n", start);
        const std::string value = headers.substr(start, finish - start);
        std::size_t used = 0;
        length = std::stoul(value, &used);
        if (value.find_first_not_of(" \t", used) != std::string::npos) throw 1;
    } catch (...) {
        respond(client, "400 Bad Request", "Invalid Content-Length"); return;
    }
    if (length > 128) {
        respond(client, "413 Payload Too Large", "Maximum 128 bytes"); return;
    }
    std::string body = request.substr(end + 4);
    while (body.size() < length) {
        const int count = static_cast<int>(recv(client, buffer,
            static_cast<int>(std::min(sizeof(buffer), length - body.size())), 0));
        if (count <= 0) return;
        body.append(buffer, static_cast<std::size_t>(count));
    }
    body.resize(length);
    if (firstLine == "POST /generate HTTP/1.1") {
        if (!body.empty()) { respond(client, "400 Bad Request", "Unexpected body"); return; }
        try {
            respond(client, "200 OK", "{\"password\":" + quote(generatePassword()) + "}", "application/json; charset=utf-8");
        } catch (const std::exception&) {
            respond(client, "500 Internal Server Error", "Generation failed");
        }
        return;
    }
    respond(client, "200 OK", toJson(checkPassword(body)), "application/json; charset=utf-8");
}
}

int main() {
#ifdef _WIN32
    WSADATA data;
    if (WSAStartup(MAKEWORD(2, 2), &data) != 0) {
        std::cerr << "Cannot initialize Winsock\n"; return 1;
    }
#endif
    const Socket server = socket(AF_INET, SOCK_STREAM, 0);
    if (server == badSocket) { std::cerr << "Cannot create socket\n"; return 1; }
    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(8080);
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK); // Доступ только с этого компьютера.
    if (bind(server, reinterpret_cast<sockaddr*>(&address), sizeof(address)) != 0 ||
        listen(server, 8) != 0) {
        std::cerr << "Cannot open port 8080. It may already be in use.\n";
        closeSocket(server); return 1;
    }
    std::cout << "Open http://127.0.0.1:8080 in your browser\n"
                 "Keep this window open. Press Ctrl+C to stop.\n" << std::flush;
    while (true) {
        const Socket client = accept(server, nullptr, nullptr);
        if (client == badSocket) break;
        handle(client);
        closeSocket(client);
    }
    closeSocket(server);
#ifdef _WIN32
    WSACleanup();
#endif
}
