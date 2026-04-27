#include "Graph.h"
#include <iostream>
#include <iomanip>

double Edge::getCost() const {
    double baseCost = distance;
    
    // Traffic penalty
    double trafficPenalty = traffic * 0.8 * distance;   // heavy traffic increases cost
    
    // Road type priority (lower cost = better)
    double roadFactor = 1.0;
    if (roadType == "highway") roadFactor = 0.6;
    else if (roadType == "main") roadFactor = 0.85;
    else if (roadType == "local") roadFactor = 1.3;
    
    return baseCost * roadFactor + trafficPenalty;
}

Graph::Graph() {
    // Constructor - can initialize if needed
}

void Graph::addNode(int id, const std::string& name, double x, double y) {
    nodes.push_back({id, name, x, y});
    if (adjList.size() <= static_cast<size_t>(id)) {
        adjList.resize(id + 1);
    }
}

void Graph::addEdge(int from, int to, double distance, double traffic, const std::string& roadType) {
    if (from >= adjList.size() || to >= adjList.size()) {
        std::cerr << "Error: Node does not exist!\n";
        return;
    }
    
    adjList[from].push_back({to, distance, traffic, roadType});
    
    // Since roads are usually bidirectional in cities, add reverse edge too
    // You can comment this if you want directed graph
    adjList[to].push_back({from, distance, traffic, roadType});
}

int Graph::findNodeIndex(const std::string& name) const {
    for (size_t i = 0; i < nodes.size(); ++i) {
        if (nodes[i].name == name) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

void Graph::printGraph() const {
    std::cout << "Graph with " << nodes.size() << " nodes:\n";
    for (size_t i = 0; i < nodes.size(); ++i) {
        std::cout << "Node " << i << " (" << nodes[i].name << "): ";
        for (const auto& edge : adjList[i]) {
            std::cout << "-> " << edge.to << " (" 
                      << std::fixed << std::setprecision(1) 
                      << edge.distance << "km, traffic=" << edge.traffic 
                      << ", " << edge.roadType << ") ";
        }
        std::cout << "\n";
    }
}

int Graph::getNodeCount() const {
    return static_cast<int>(nodes.size());
}

const std::vector<Node>& Graph::getNodes() const {
    return nodes;
}

const std::vector<std::vector<Edge>>& Graph::getAdjList() const {
    return adjList;
}