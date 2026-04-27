#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
#include <string>
#include <utility>   // for std::pair

struct Node {
    int id;
    std::string name;
    double x, y;
};

struct Edge {
    int to;
    double distance;
    double traffic;
    std::string roadType;
    
    double getCost() const;
};

class Graph {
private:
    std::vector<Node> nodes;
    std::vector<std::vector<Edge>> adjList;
    
    int findNodeIndex(const std::string& name) const;

public:
    Graph();
    
    void addNode(int id, const std::string& name, double x = 0, double y = 0);
    void addEdge(int from, int to, double distance, double traffic, const std::string& roadType);
    
    void printGraph() const;
    
    int getNodeCount() const;
    const std::vector<Node>& getNodes() const;
    const std::vector<std::vector<Edge>>& getAdjList() const;

    // Dijkstra
    std::pair<std::vector<int>, double> dijkstra(int start, int end) const;
    std::string getPathAsString(const std::vector<int>& path) const;

    // New functions for Phase 4
    bool addNodeByName(const std::string& name, double x = 0, double y = 0);
    int getNodeIdByName(const std::string& name) const;
    void loadFromFile(const std::string& filename);
};

#endif 