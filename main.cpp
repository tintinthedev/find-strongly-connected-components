#include <printf.h>
#include "Graph.h"

int main() 
{
    Graph* g = new Graph();
    Node n1 = {label: "A"};
    Node n2 = {label: "B"};
    Node n3 = {label: "C"};
    Node n4 = {label: "D"};

    g->addNode(n1);
    g->addNode(n2);
    g->addNode(n3);
    g->addNode(n4);

    g->addEdge("A", "C");
    g->addEdge("C", "A");
    g->addEdge("A", "B");
    g->addEdge("B", "C");
    g->addEdge("C", "D");
    g->addEdge("D", "A");

    for(std::vector<std::string> component : g->connectedComponents())
    {
        for(std::string componentNodeLabel : component)
        {
            std::printf("%s", componentNodeLabel.c_str());
        }

        std::printf("\n");
    }
}