#ifndef GRAPH_H
#define GRAPH_H

#include <unordered_map>
#include <vector>
#include <string>
#include <utility>

// Type alias for clarity. Our graph is represented as an adjacency list,
// where each state (string) maps to a vector of (neighbor, distance) pairs.
using Graph = std::unordered_map<std::string, std::vector<std::pair<std::string, double>>>;

// Builds and returns the small US graph with hardcoded edges.
Graph buildUSGraph();

// Builds a large random graph with the specified number of vertices and edges.
Graph buildLargeGraph(int numVertices, int numEdges);

#endif // GRAPH_H