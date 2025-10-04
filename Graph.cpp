#include "Graph.h"

Graph::Graph() 
{
    this->structure = {};
    this->nodesCount = 0;
}

void Graph::addNode(Node node)
{
    this->structure.insert({node.label, std::vector<Node>()});
    this->nodesCount++;
}

void Graph::addEdge(std::string from, std::string to)
{
    this->structure[from].push_back(Node{label: to});
}

std::vector<Node> Graph::adjacents(Node node)
{
    std::vector<Node> adjacentNodes;

    for(Node n : this->structure[node.label])
    {
        adjacentNodes.push_back(n);
    }

    return adjacentNodes;
}

std::vector<Node> Graph::inverseAdjacents(Node node)
{
    std::vector<Node> inverseAdjacentNodes;

    for(auto it = this->structure.begin(); it != this->structure.end(); it++)
    {
        for(auto adjNodeIt = it->second.begin(); adjNodeIt < it->second.end(); adjNodeIt++)
        {
            if(adjNodeIt->label != node.label) 
                continue;

            inverseAdjacentNodes.push_back(Node{label: it->first});
        }
    }

    return inverseAdjacentNodes;
}

void Graph::dfs(Node node, std::vector<std::string>* visitedNodes)
{
    for(int i = 0; i < visitedNodes->size(); i++)
    {
        if(visitedNodes->at(i) == node.label)
            return;
    }

    visitedNodes->push_back(node.label);

    for(Node n : this->adjacents(node))
    {
        return this->dfs(n, visitedNodes);
    }
}

void Graph::idfs(Node node, std::vector<std::string>* visitedNodes)
{
    for(int i = 0; i < visitedNodes->size(); i++)
    {
        if(visitedNodes->at(i) == node.label)
            return;
    }

    visitedNodes->push_back(node.label);

    for(Node n : this->inverseAdjacents(node))
    {
        return this->idfs(n, visitedNodes);
    }
}

std::vector<std::string> Graph::directTransitiveClosure(Node node)
{
    std::vector<std::string> closure;

    closure.push_back(node.label);

    for(Node n : this->adjacents(node))
    {
        this->dfs(n, &closure);
    }

    return closure;
}

std::vector<std::string> Graph::inverseTransitiveClosure(Node node)
{
    std::vector<std::string> closure;

    closure.push_back(node.label);

    for(Node n : this->inverseAdjacents(node))
    {
        this->idfs(n, &closure);
    }

    return closure;
}

// TODO: Make this work correctly
std::vector<std::vector<std::string>> Graph::connectedComponents() 
{ 
    std::vector<std::vector<std::string>> components;
    components.resize(this->nodesCount);

    for(auto it = this->structure.begin(); it != this->structure.end(); it++) 
    { 
        std::vector<std::string> dtc = this->directTransitiveClosure(Node{label: it->first}); 
        std::vector<std::string> itc = this->inverseTransitiveClosure(Node{label: it->first}); 
        
        for(int i = 0; i < dtc.size(); i++) 
        { 
            for(int j = 0; j < itc.size(); j++) 
            { 
                if(dtc.at(i) == itc.at(j)) components.at(i).push_back(itc.at(j)); 
            } 
        } 
    } 
    return components; 
}
