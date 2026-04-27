#include "Graph.h"
#include <iostream>
#include <iomanip>

int main() {
    std::cout << "=====================================\n";
    std::cout << "   Smart Route Planner - Phase 4     \n";
    std::cout << "   Larger Graph + Name Support       \n";
    std::cout << "=====================================\n\n";

    Graph g;

    // Create bigger Karachi road network using node names
    g.addNodeByName("Saddar");
    g.addNodeByName("Clifton");
    g.addNodeByName("Defence");
    g.addNodeByName("Korangi");
    g.addNodeByName("North Nazimabad");
    g.addNodeByName("Gulshan-e-Iqbal");
    g.addNodeByName("Malir");

    // Add roads
    g.addEdge(0, 1, 6.5, 0.3, "main");
    g.addEdge(0, 2, 9.0, 0.1, "highway");
    g.addEdge(1, 2, 4.0, 0.8, "local");
    g.addEdge(1, 3, 10.5, 0.4, "main");
    g.addEdge(2, 3, 7.0, 0.2, "highway");
    g.addEdge(0, 4, 5.0, 0.6, "main");
    g.addEdge(4, 3, 11.0, 0.5, "local");
    g.addEdge(1, 5, 5.5, 0.2, "main");
    g.addEdge(5, 3, 8.0, 0.3, "main");
    g.addEdge(2, 6, 12.0, 0.4, "highway");
    g.addEdge(6, 3, 9.5, 0.6, "main");

    std::cout << "Large Karachi Road Network Created Successfully!\n\n";
    g.printGraph();

    std::cout << "\n=== Smart Route Examples ===\n";

    // Test 1: Saddar to Korangi
    int start = g.getNodeIdByName("Saddar");
    int end = g.getNodeIdByName("Korangi");
    auto result = g.dijkstra(start, end);
    std::vector<int> path = result.first;
    double cost = result.second;

    if (!path.empty() && cost >= 0) {
        std::cout << "From Saddar to Korangi:\n";
        std::cout << "   Path      : " << g.getPathAsString(path) << "\n";
        std::cout << std::fixed << std::setprecision(2);
        std::cout << "   Smart Cost: " << cost << "\n\n";
    }

    // Test 2: Clifton to Malir
    start = g.getNodeIdByName("Clifton");
    end = g.getNodeIdByName("Malir");
    result = g.dijkstra(start, end);
    path = result.first;
    cost = result.second;

    if (!path.empty() && cost >= 0) {
        std::cout << "From Clifton to Malir:\n";
        std::cout << "   Path      : " << g.getPathAsString(path) << "\n";
        std::cout << "   Smart Cost: " << cost << "\n";
    }

    std::cout << "\nPhase 4 completed successfully!\n";
    std::cout << "Ready for File Handling and GUI.\n";

    std::cout << "\nPress Enter to exit...";
    std::cin.get();
    return 0;
}