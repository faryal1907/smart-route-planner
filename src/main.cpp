#include "Graph.h"
#include <iostream>

int main() {
    std::cout << "=====================================\n";
    std::cout << "   Smart Route Planner - Phase 2     \n";
    std::cout << "=====================================\n\n";

    Graph g;

    // Add some sample nodes (Karachi area example)
    g.addNode(0, "Saddar", 0, 0);
    g.addNode(1, "Clifton", 5, 3);
    g.addNode(2, "Defence", 8, 2);
    g.addNode(3, "Korangi", 12, 7);
    g.addNode(4, "North Nazimabad", 3, 8);

    // Add some roads with different conditions
    g.addEdge(0, 1, 6.5, 0.3, "main");      // moderate traffic
    g.addEdge(0, 2, 9.0, 0.1, "highway");   // low traffic, good road
    g.addEdge(1, 2, 4.0, 0.8, "local");     // heavy traffic, local road
    g.addEdge(1, 3, 10.5, 0.4, "main");
    g.addEdge(2, 3, 7.0, 0.2, "highway");
    g.addEdge(0, 4, 5.0, 0.6, "main");
    g.addEdge(4, 3, 11.0, 0.5, "local");

    std::cout << "Sample Karachi road network created!\n\n";
    g.printGraph();

    std::cout << "\nPhase 2 completed successfully!\n";
    std::cout << "Graph with " << g.getNodeCount() << " nodes is ready.\n";
    std::cout << "Next: Phase 3 - Dijkstra Algorithm\n";

    std::cout << "\nPress Enter to exit...";
    std::cin.get();
    return 0;
}