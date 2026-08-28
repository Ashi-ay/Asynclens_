#include <iostream>
#include <thread>
#include <chrono>
#include "profiler.h"
#include "analyzer.h"

int main() {
    ix::initNetSystem();

    ProfilerServer server(9999);
    server.start();

    std::cout << "Profiler active. Trigger browser events in demo app.\n";

    // Periodically log graph statistics every 10 seconds
    std::thread statsThread([&server]() {
        while (true) {
            std::this_thread::sleep_for(std::chrono::seconds(10));
            Analyzer analyzer(server.getGraph());
            analyzer.printSummary();
            analyzer.printSlowestOperations();
        }
        });
    statsThread.detach();

    // Keep main thread running
    while (true) {
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    ix::uninitNetSystem();
    return 0;
}