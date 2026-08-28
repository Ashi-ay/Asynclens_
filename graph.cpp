#include "graph.h"

void AsyncGraph::addStartEvent(const AsyncEvent& event) {
    AsyncNode node;
    node.startEvent = event;

    if (event.parentId.has_value()) {
        std::string pId = event.parentId.value();
        if (nodes_.find(pId) != nodes_.end()) {
            nodes_[pId].childrenIds.push_back(event.id);
        }
    }

    nodes_[event.id] = node;
}

void AsyncGraph::addEndEvent(const AsyncEvent& event) {
    auto it = nodes_.find(event.id);
    if (it != nodes_.end()) {
        it->second.endEvent = event;
        it->second.duration = event.timestamp - it->second.startEvent.timestamp;
    }
}

const std::unordered_map<std::string, AsyncNode>& AsyncGraph::getNodes() const {
    return nodes_;
}