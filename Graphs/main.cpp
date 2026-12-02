#include <iostream>
#include "graph.h"

// just to see if creating the graphs work as intended
void printNeighbors(Graph& g, int v)
{
    std::cout << "neighbors(" << v << "): ";
    for(const auto& [n, w]: g.neighbors(v))
        std::cout << "(" << n << ", " << w << ") ";
    std::cout << '\n';
}

// prints the result, showing vertex numbers as letters: 0 = A, 1 = B, ...
void printPath(Graph& g, int src, int des)
{
    BeelineTo result = g.shortestPath(src, des);

    if (result.path.empty()) {
        std::cout << "No path exists\n";
        return;
    }

    std::cout << "Path: ";
    for (std::size_t i = 0; i < result.path.size(); i++) {
        std::cout << char('A' + result.path[i]);
        if (i + 1 < result.path.size()) std::cout << " -> ";
    }
    std::cout << "\nTotal distance: " << result.cost << '\n';
}

int main()
{
    Graph g(Graph::Type::UNDIRECTED);
    for (int i = 0; i < 7; i++)
        g.addVertex();

    // refer to test_cases.png as provided on Canvas
    g.addEdge(0, 1, 4,  "A-B");
    g.addEdge(0, 2, 2,  "A-C");
    g.addEdge(1, 2, 1,  "B-C");
    g.addEdge(1, 3, 5,  "B-D");
    g.addEdge(2, 3, 8,  "C-D");
    g.addEdge(2, 4, 10, "C-E");
    g.addEdge(3, 4, 2,  "D-E");
    g.addEdge(3, 5, 6,  "D-F");
    g.addEdge(4, 5, 2,  "E-F");

    printPath(g, 0, 5);

    return 0;
}