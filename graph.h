#pragma once
#include <string>
#include <unordered_map>
#include <vector>
#include <memory>
#include "asyncevent.h"

struct AsyncNode {
    AsyncEvent startEvent;
    std::optional<AsyncEvent> endEvent;
    double duration = -1.0;
    std::vector<std::string> childrenIds;
};

class AsyncGraph {
public:
    void addStartEvent(const AsyncEvent& event);
    void addEndEvent(const AsyncEvent& event);

    const std::unordered_map<std::string, AsyncNode>& getNodes() const;

private:
    std::unordered_map<std::string, AsyncNode> nodes_;
};