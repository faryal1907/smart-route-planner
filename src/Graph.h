#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
#include <string>
#include <unordered_map>

struct Node {
    int id;
    std::string name;
    double x, y;        // For future map drawing
};

struct Edge {
    int to;                    // destination node id
    double distance;           // in km
    double traffic;            // 0.0 = no traffic, 1.0 = heavy traffic
    std::string roadType;      // "highway", "main", "local"
    
    // Calculated cost (will be used in Dijkstra)
    double getCost() const;
};

class Graph {
private:
    std::vector<Node> nodes;
    std::vector<std::vector<Edge>> adjList;   // Adjacency List: node_id -> list of edges
    
    // Helper to find node index by name
    int findNodeIndex(const std::string& name) const;

public:
    Graph();
    
    // Basic operations
    void addNode(int id, const std::string& name, double x = 0, double y = 0);
    void addEdge(int from, int to, double distance, double traffic, const std::string& roadType);
    
    // For debugging
    void printGraph() const;
    
    // Getters
    int getNodeCount() const;
    const std::vector<Node>& getNodes() const;
    const std::vector<std::vector<Edge>>& getAdjList() const;
};

#endif