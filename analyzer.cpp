#include "analyzer.h"
#include <algorithm>

Analyzer::Analyzer(const AsyncGraph& graph) : graph_(graph) {}

void Analyzer::printSummary() const {
    const auto& nodes = graph_.getNodes();
    std::cout << "\n=== ASYNC GRAPH SUMMARY ===\n";
    std::cout << "Total Tracked Operations: " << nodes.size() << "\n";

    for (const auto& [id, node] : nodes) {
        std::cout << "[" << node.startEvent.type << "] "
            << id.substr(0, 8) << "... | Duration: ";
        if (node.duration >= 0) {
            std::cout << node.duration << " ms";
        }
        else {
            std::cout << "IN-FLIGHT";
        }
        std::cout << " | Children: " << node.childrenIds.size() << "\n";
    }
    std::cout << "===========================\n\n";
}

void Analyzer::printSlowestOperations(size_t topN) const {
    std::vector<AsyncNode> completedNodes;
    for (const auto& [id, node] : graph_.getNodes()) {
        if (node.duration >= 0) {
            completedNodes.push_back(node);
        }
    }

    std::sort(completedNodes.begin(), completedNodes.end(),
        [](const AsyncNode& a, const AsyncNode& b) {
            return a.duration > b.duration;
        });

    std::cout << "\n=== TOP " << topN << " SLOWEST OPERATIONS ===\n";
    for (size_t i = 0; i < std::min(topN, completedNodes.size()); ++i) {
        const auto& n = completedNodes[i];
        std::cout << i + 1 << ". [" << n.startEvent.type << "] "
            << n.startEvent.id.substr(0, 8) << "... -> "
            << n.duration << " ms\n";
    }
    std::cout << "=====================================\n\n";
}