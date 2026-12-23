#ifndef GRAPH_H
#define GRAPH_H

#include <vector>

using namespace std;

// Undirected graph stored as an adjacency list.
// Vertices are numbered 0, 1, ..., vertexCount - 1.
class Graph {
public:
    explicit Graph(int vertexCount = 0);

    void addEdge(int first, int second);
    bool hasEdge(int first, int second) const;

    int getVertexCount() const;
    int getDegree(int vertex) const;
    const vector<int>& getNeighbors(int vertex) const;

    // Greedy graph coloring.
    // Visits the vertices in the given order and gives each vertex the smallest
    // color (0, 1, 2, ...) that is not used by any of its already colored neighbors.
    // Returns colors[vertex] for every vertex.
    vector<int> greedyColoring(const vector<int>& order) const;

private:
    vector<vector<int>> adjacencyList;
};

#endif
