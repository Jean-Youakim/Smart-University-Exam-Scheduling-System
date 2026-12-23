#include "Graph.h"

using namespace std;

Graph::Graph(int vertexCount)
    : adjacencyList(vertexCount)
{
}

void Graph::addEdge(int first, int second)
{
    if (first == second || hasEdge(first, second)) {
        return;
    }
    adjacencyList[first].push_back(second);
    adjacencyList[second].push_back(first);
}

bool Graph::hasEdge(int first, int second) const
{
    for (int neighbor : adjacencyList[first]) {
        if (neighbor == second) {
            return true;
        }
    }
    return false;
}

int Graph::getVertexCount() const
{
    return static_cast<int>(adjacencyList.size());
}

int Graph::getDegree(int vertex) const
{
    return static_cast<int>(adjacencyList[vertex].size());
}

const vector<int>& Graph::getNeighbors(int vertex) const
{
    return adjacencyList[vertex];
}

vector<int> Graph::greedyColoring(const vector<int>& order) const
{
    const int NO_COLOR = -1;
    int vertexCount = getVertexCount();
    vector<int> colors(vertexCount, NO_COLOR);

    for (int vertex : order) {
        // Mark the colors that the already colored neighbors are using.
        // A vertex has at most vertexCount - 1 neighbors, so vertexCount colors are always enough.
        vector<bool> usedByNeighbor(vertexCount, false);
        for (int neighbor : adjacencyList[vertex]) {
            if (colors[neighbor] != NO_COLOR) {
                usedByNeighbor[colors[neighbor]] = true;
            }
        }

        // Reuse the smallest color that no neighbor has; a new color is only created when needed.
        int color = 0;
        while (usedByNeighbor[color]) {
            color++;
        }
        colors[vertex] = color;
    }
    return colors;
}
