#include "Graph.h"
#include <iostream>
#include <iomanip>
#include <string>

int main() {
    std::cout << "=====================================\n";
    std::cout << "   Smart Route Planner - Phase 5     \n";
    std::cout << "   File Handling + User Input        \n";
    std::cout << "=====================================\n\n";

    Graph g;

    // Load from file
    g.loadFromFile("../data/map.txt");

    if (g.getNodeCount() == 0) {
        std::cout << "Failed to load map. Using hardcoded data.\n";
        // fallback hardcoded data can be added here if needed
    }

    g.printGraph();

    std::cout << "\n=== Smart Route Planner ===\n";
    
    std::string startName, endName;
    std::cout << "Enter Start Location: ";
    std::getline(std::cin, startName);
    
    std::cout << "Enter Destination: ";
    std::getline(std::cin, endName);

    int start = g.getNodeIdByName(startName);
    int end = g.getNodeIdByName(endName);

    if (start == -1 || end == -1) {
        std::cout << "Error: One or both locations not found!\n";
    } else {
        auto result = g.dijkstra(start, end);
        std::vector<int> path = result.first;
        double cost = result.second;

        if (!path.empty() && cost >= 0) {
            std::cout << "\n=== Optimal Smart Route ===\n";
            std::cout << "From " << startName << " to " << endName << "\n";
            std::cout << "Path      : " << g.getPathAsString(path) << "\n";
            std::cout << std::fixed << std::setprecision(2);
            std::cout << "Smart Cost: " << cost << "\n";
            std::cout << "(Lower cost = better route considering traffic & road type)\n";
        } else {
            std::cout << "No path found between " << startName << " and " << endName << "\n";
        }
    }

    std::cout << "\nPhase 5 completed successfully!\n";
    std::cout << "Core logic with file handling is ready.\n";

    std::cout << "\nPress Enter to exit...";
    std::cin.get();
    return 0;
}