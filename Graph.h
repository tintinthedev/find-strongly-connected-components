#pragma once
#include "Node.h"
#include "map"
#include <vector>
#include <string>

class Graph 
{
private:
    std::map<std::string, std::vector<Node>> structure;

    int nodesCount;

    void dfs(Node node, std::vector<std::string>* vistedNodes);

    void idfs(Node node, std::vector<std::string>* visitedNodes);

    std::vector<std::string> directTransitiveClosure(Node node);

    std::vector<Node> adjacents(Node node);

    std::vector<Node> inverseAdjacents(Node node);

    std::vector<std::string> inverseTransitiveClosure(Node node);

public:
    Graph();

    void addNode(Node node);

    void addEdge(std::string from, std::string to);

    std::vector<std::vector<std::string>> connectedComponents();
};