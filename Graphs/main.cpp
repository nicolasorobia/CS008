#include <iostream>
#include "graph.h"

void printNeighbors(Graph& g, int v)
{
    std::cout << "neighbors(" << v << "): ";
    for(const auto& [n, w]: g.neighbors(v))
        std::cout << "(" << n << ", " << w << ") ";
    std::cout << '\n';
}

// ex. UNDIRECTED
// (0) --3-- (1)
//  |       /
//  2     5
//  |   /
// (2)

int main()
{
    Graph g(Graph::Type::UNDIRECTED);
    for (int i = 0; i < 3; i++)
        g.addVertex(); // 0 1 2

    g.addEdge(0, 1, 3, "A");
    g.addEdge(0, 2, 2, "B");
    g.addEdge(1, 2, 5, "C");

    for (int v = 0; v < 3; v++)
        printNeighbors(g, v);

    return 0;
}