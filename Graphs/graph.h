#pragma once

#include <vector>
#include <set>
#include <map>
#include <string>
#include <utility>


// add vertices to this graph
// return the neighbors
// implement the shortest path

// ex. UNDIRECTED
// (0) --3-- (1)
//  |       /
//  2     5
//  |   /
// (2)

struct BeelineTo
{
    std::vector<int> path; // empty if no path exists
    int cost = 0;
};

class Graph
{
public:
    enum class Type {DIRECTED, UNDIRECTED};

    // default graph is UNDIRECTED when constructed
    Graph(Type type = Type::UNDIRECTED); 
    
    void addVertex();

    void addEdge   (int src, int des);
    void setWeight (int src, int des, int weight = 0);
    void setLabel  (int src, int des, const std::string& label);

    // "have an ugly ass function that does all 3 above" says Prof. Dave
    void addEdge(int src, int des, int weight, const std::string& label);

    // ex. neigbors(0) returns {(1, 3), (2, 2)}
    std::set<std::pair<int, int>> neighbors(int vertex);

    // Dijkstra
    BeelineTo shortestPath(int src, int des);

private:
    int _vertices = 0;

    // ex.
    // _adjacencyList[0] = { (1, 3), (2, 2) }
    // _adjacencyList[1] = { (0, 3), (2, 5) }
    // _adjacencyList[2] = { (0, 2), (1, 5) }
    std::vector<std::vector<std::pair<int, int>>>  _adjacencyList;

    // remembers type of graph for addEdge to store once or twice
    Type _type;

    // edge (src, des) -> label
    std::map<std::pair<int, int>, std::string> _labels;

    // throws an error if v isn't a real vertex
    void _checkVertex(int v) const;

    // weight of edge src -> des, or -1 if there is no edge
    int _weight(int src, int des) const;
};

