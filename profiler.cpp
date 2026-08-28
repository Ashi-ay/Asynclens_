#include "profiler.h"
#include <iostream>

ProfilerServer::ProfilerServer(int port) : port_(port), server_(port) {}

void ProfilerServer::start() {
    server_.setOnConnectionCallback([this](std::shared_ptr<ix::WebSocket> webSocket,
        std::shared_ptr<ix::ConnectionState> connectionState) {
            webSocket->setOnMessageCallback([this, webSocket](const ix::WebSocketMessagePtr& msg) {
                if (msg->type == ix::WebSocketMessageType::Open) {
                    std::cout << "[C++ Profiler] Agent connected!\n";
                }
                else if (msg->type == ix::WebSocketMessageType::Close) {
                    std::cout << "[C++ Profiler] Agent disconnected.\n";
                }
                else if (msg->type == ix::WebSocketMessageType::Message) {
                    this->handleMessage(msg->str);
                }
                });
        });

    auto res = server_.listen();
    if (!res.first) {
        std::cerr << "[C++ Profiler] Error: " << res.second << "\n";
        return;
    }

    server_.start();
    std::cout << "[C++ Profiler] Listening on ws://localhost:" << port_ << "\n";
}

void ProfilerServer::stop() {
    server_.stop();
}

void ProfilerServer::handleMessage(const std::string& payload) {
    try {
        json j = json::parse(payload);
        AsyncEvent event = j.get<AsyncEvent>();
        processEvent(event);
    }
    catch (const std::exception& e) {
        std::cerr << "[C++ Profiler] Parse error: " << e.what() << "\n";
    }
}

void ProfilerServer::processEvent(const AsyncEvent& event) {
    std::lock_guard<std::mutex> lock(mutex_);

    std::cout << "[RECVD] " << event.type << " | " << event.phase
        << " | ID: " << event.id.substr(0, 8) << "...\n";

    if (event.phase == "START") {
        graph_.addStartEvent(event);
    }
    else if (event.phase == "END" || event.phase == "ERROR") {
        graph_.addEndEvent(event);
    }
}