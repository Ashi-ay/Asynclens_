#pragma once
#include <memory>
#include <mutex>
#include <ixwebsocket/IXWebSocketServer.h>
#include "graph.h"
#include "analyzer.h"

class ProfilerServer {
public:
    explicit ProfilerServer(int port = 9999);
    void start();
    void stop();

    const AsyncGraph& getGraph() const { return graph_; }

private:
    void handleMessage(const std::string& payload);
    void processEvent(const AsyncEvent& event);

    int port_;
    ix::WebSocketServer server_;
    std::mutex mutex_;
    AsyncGraph graph_;
};