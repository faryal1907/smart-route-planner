#include "Graph.h"
#include <iostream>
#include <iomanip>
#include <queue>
#include <limits>
#include <algorithm>
#include <utility>
#include <fstream>
#include <sstream>

double Edge::getCost() const {
    double baseCost = distance;
    double trafficPenalty = traffic * 0.8 * distance;
    
    double roadFactor = 1.0;
    if (roadType == "highway") roadFactor = 0.6;
    else if (roadType == "main")   roadFactor = 0.85;
    else if (roadType == "local")  roadFactor = 1.3;
    
    return baseCost * roadFactor + trafficPenalty;
}

Graph::Graph() {}

void Graph::addNode(int id, const std::string& name, double x, double y) {
    nodes.push_back({id, name, x, y});
    if (adjList.size() <= static_cast<size_t>(id)) {
        adjList.resize(id + 1);
    }
}

bool Graph::addNodeByName(const std::string& name, double x, double y) {
    int id = static_cast<int>(nodes.size());
    addNode(id, name, x, y);
    return true;
}

void Graph::addEdge(int from, int to, double distance, double traffic, const std::string& roadType) {
    if (from >= static_cast<int>(adjList.size()) || to >= static_cast<int>(adjList.size())) {
        std::cerr << "Error: Node does not exist!\n";
        return;
    }
    
    adjList[from].push_back({to, distance, traffic, roadType});
    adjList[to].push_back({from, distance, traffic, roadType}); // bidirectional
}

int Graph::findNodeIndex(const std::string& name) const {
    for (size_t i = 0; i < nodes.size(); ++i) {
        if (nodes[i].name == name) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

int Graph::getNodeIdByName(const std::string& name) const {
    return findNodeIndex(name);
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

// ====================== DIJKSTRA ======================
std::pair<std::vector<int>, double> Graph::dijkstra(int start, int end) const {
    int n = static_cast<int>(nodes.size());
    if (start < 0 || start >= n || end < 0 || end >= n) {
        return std::make_pair(std::vector<int>(), -1.0);
    }

    std::vector<double> dist(n, std::numeric_limits<double>::infinity());
    std::vector<int> prev(n, -1);
    dist[start] = 0.0;

    using pii = std::pair<double, int>;
    std::priority_queue<pii, std::vector<pii>, std::greater<pii>> pq;
    pq.push(std::make_pair(0.0, start));

    while (!pq.empty()) {
        auto front = pq.top(); pq.pop();
        double cost = front.first;
        int u = front.second;

        if (cost > dist[u]) continue;

        for (const auto& edge : adjList[u]) {
            double newCost = cost + edge.getCost();
            if (newCost < dist[edge.to]) {
                dist[edge.to] = newCost;
                prev[edge.to] = u;
                pq.push(std::make_pair(newCost, edge.to));
            }
        }
    }

    if (dist[end] == std::numeric_limits<double>::infinity()) {
        return std::make_pair(std::vector<int>(), -1.0);
    }

    std::vector<int> path;
    for (int at = end; at != -1; at = prev[at]) {
        path.push_back(at);
    }
    std::reverse(path.begin(), path.end());

    return std::make_pair(path, dist[end]);
}

std::string Graph::getPathAsString(const std::vector<int>& path) const {
    if (path.empty()) return "No path found";
    
    std::string result = nodes[path[0]].name;
    for (size_t i = 1; i < path.size(); ++i) {
        result += " -> " + nodes[path[i]].name;
    }
    return result;
}

// ====================== FILE LOADING ======================
void Graph::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file '" << filename << "'\n";
        return;
    }

    nodes.clear();
    adjList.clear();

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;

        std::istringstream iss(line);
        char type;
        iss >> type;

        if (type == 'N') {
            int id;
            std::string name;
            double x, y;
            iss >> id >> name >> x >> y;
            addNode(id, name, x, y);
        } 
        else if (type == 'E') {
            int from, to;
            double distance, traffic;
            std::string roadType;
            iss >> from >> to >> distance >> traffic >> roadType;
            addEdge(from, to, distance, traffic, roadType);
        }
    }

    file.close();
    std::cout << "Successfully loaded " << getNodeCount() << " nodes from " << filename << "\n";
}