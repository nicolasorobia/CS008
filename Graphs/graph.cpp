#include "graph.h"
#include <queue>
#include <limits>
#include <algorithm>
#include <functional>
#include <stdexcept> // for invalid vertex/weights

// constructor
Graph::Graph(Type type) : _type(type) {}

void Graph::_checkVertex(int v) const
{
    // valid vertex numbers are 0 to (_vertices - 1)
    // 3 vertices means (0, 1, 2) nodes
    if (v < 0 || v >= _vertices)
        throw std::out_of_range("vertex " + std::to_string(v) + " doesn't exist");
}

int Graph::_weight(int src, int des) const
{
    for(const auto& edge: _adjacencyList[src])
        if (edge.first == des) return edge.second;
    return -1;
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

    // Dijkstra needs non-negative weights
    if (weight < 0)
        throw std::invalid_argument("weight must be non-negative");

    for (auto& edge : _adjacencyList[src])
        if (edge.first == des) edge.second = weight;
    
    if (_type == Type::UNDIRECTED)
        for (auto& edge : _adjacencyList[des])
            if (edge.first == src) edge.second = weight;
}

// one func to rule them all, and the graph that binds them
void Graph::addEdge(int src, int des, int weight, const std::string& label)
{
    _checkVertex(src);
    _checkVertex(des);

    if (weight < 0)
        throw std::invalid_argument("weight must be non-negative");

    // multiple edges: keep the cheapest one
    int existing = _weight(src, des);
    if (existing != -1 && existing <= weight) return;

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

BeelineTo Graph::shortestPath(int src, int des)
{
    _checkVertex(src);
    _checkVertex(des);

    // for each vertex v in G: dist[v] <- infinity, prev[v] <- undefined
    const int INF = std::numeric_limits<int>::max();
    std::vector<int> dist(_vertices, INF);         // i.e. cost
    std::vector<int> prev(_vertices, -1);          // i.e. path, -1 = undefined
    dist[src] = 0;

    // min-priority queue of (distance, vertex) pairs
    using DistVertex = std::pair<int, int>;
    std::priority_queue<DistVertex, std::vector<DistVertex>, std::greater<DistVertex>> pq;
    pq.push({0, src});

    while (!pq.empty())
    {
        // d (distance) = pq.top().first 
        // u (vertex)   = pq.top().second 
        auto [d, u] = pq.top();                     // extract min
        pq.pop();

        if (d > dist[u]) continue;                  // stale entry  : u already cheaper
        if (u == des)    break;                     // target popped: its distance is final (i.e. vertex visited)
        
        // v = neighbor vector, w = edge weight from u to v
        for (const auto& [v, w] : _adjacencyList[u])
        {
            int alt = dist[u] + w;
            // update the distance that is shorter
            if (alt < dist[v])
            {
                dist[v] = alt;
                prev[v] = u;
                pq.push({alt, v});
            }
        }
    }

    if (dist[des] == INF) return {};                // no path: empty path, cost 0

    // walk prev[] backwards from des; stops at src because prev[src] = -1
    std::vector<int> path;
    for (int x = des; x != -1; x = prev[x])
        path.push_back(x);                         // builds  des ... src
    std::reverse(path.begin(), path.end());        // flip to src ... des

    return {path, dist[des]};
}