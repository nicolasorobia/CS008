#include "graph.h"
#include <stdexcept> // for invalid vertex numbers

// constructor
Graph::Graph(Type type) : _type(type) {}

void Graph::_checkVertex(int v) const
{
    // valid vertex numbers are 0 to _vertices - 1
    // 3 vertices means (0, 1, 2) nodes
    if (v < 0 || v >= _vertices)
        throw std::out_of_range("vertex " + std::to_string(v) + " doesn't exist");
}

void Graph::addVertex()
{
    _adjacencyList.push_back({}); // adds an empty list
    _vertices++;
}

void Graph::addEdge(int src, int des)
{
    _checkVertex(src);
    _checkVertex(des);

    // if des is already a neighbor, edge exists so do nothing
    for (const auto& edge : _adjacencyList[src])
        if (edge.first == des) return;

    _adjacencyList[src].push_back({des, 1});
    if (_type == Type::UNDIRECTED)
        _adjacencyList[des].push_back({src, 1});
}

void Graph::setWeight(int src, int des, int weight)
{
    _checkVertex(src);
    _checkVertex(des);

    for (auto& edge : _adjacencyList[src])
        if (edge.first == des) edge.second = weight;
    
    if (_type == Type::UNDIRECTED)
        for (auto& edge : _adjacencyList[des])
            if (edge.first == src) edge.second = weight;
}

// one func to rule them all, and the graph that binds them
void Graph::addEdge(int src, int des, int weight, const std::string& label)
{
    addEdge(src, des);
    setWeight(src, des, weight);
    setLabel(src, des, label);
}

void Graph::setLabel(int src, int des, const std::string & label)
{
    _checkVertex(src);
    _checkVertex(des);

    _labels[{src, des}] = label;
    if (_type == Type::UNDIRECTED)
        _labels[{des, src}] = label;
}

std::set<std::pair<int, int>> Graph::neighbors(int vertex)
{
    _checkVertex(vertex);
    return std::set<std::pair<int, int>>(_adjacencyList[vertex].begin(), _adjacencyList[vertex].end());
}