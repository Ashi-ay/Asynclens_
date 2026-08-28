#pragma once
#include "graph.h"
#include <iostream>

class Analyzer {
public:
    explicit Analyzer(const AsyncGraph& graph);
    void printSummary() const;
    void printSlowestOperations(size_t topN = 5) const;

private:
    const AsyncGraph& graph_;
};