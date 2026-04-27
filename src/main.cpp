#include "Graph.h"
#include <iostream>
#include <iomanip>

int main() {
    std::cout << "=====================================\n";
    std::cout << "   Smart Route Planner - Phase 3     \n";
    std::cout << "   Dijkstra Algorithm (GCC 6.3 compatible)\n";
    std::cout << "=====================================\n\n";

    Graph g;

    // Sample Karachi network
    g.addNode(0, "Saddar");
    g.addNode(1, "Clifton");
    g.addNode(2, "Defence");
    g.addNode(3, "Korangi");
    g.addNode(4, "North Nazimabad");

    g.addEdge(0, 1, 6.5, 0.3, "main");
    g.addEdge(0, 2, 9.0, 0.1, "highway");
    g.addEdge(1, 2, 4.0, 0.8, "local");
    g.addEdge(1, 3, 10.5, 0.4, "main");
    g.addEdge(2, 3, 7.0, 0.2, "highway");
    g.addEdge(0, 4, 5.0, 0.6, "main");
    g.addEdge(4, 3, 11.0, 0.5, "local");

    std::cout << "Sample Road Network Created Successfully!\n\n";
    g.printGraph();

    std::cout << "\n=== Finding Smart Optimal Route ===\n";
    
    std::pair<std::vector<int>, double> result = g.dijkstra(0, 3);  // Saddar to Korangi
    std::vector<int> path = result.first;
    double totalCost = result.second;

    if (!path.empty() && totalCost >= 0) {
        std::cout << "Optimal Path : " << g.getPathAsString(path) << "\n";
        std::cout << std::fixed << std::setprecision(2);
        std::cout << "Total Smart Cost : " << totalCost << "\n";
        std::cout << " (considers distance + traffic + road priority)\n";
    } else {
        std::cout << "No path found from source to destination!\n";
    }

    std::cout << "\nPhase 3 completed successfully!\n";
    std::cout << "Dijkstra with custom weights is working.\n";

    std::cout << "\nPress Enter to exit...";
    std::cin.get();
    return 0;
}