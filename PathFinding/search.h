#ifndef SEARCH_H
#define SEARCH_H

#include <cstddef>
#include <string>
#include <functional>
#include "graph.h"

// Runs Dijkstra's Algorithm on the given graph from start to goal.
// Returns runtime (ms), maximum fringe size, total nodes expanded, and maximum fill (closed set size).
void dijkstra(const Graph &graph, const std::string &start, const std::string &goal,
              double &runtime, size_t &maxFringe, size_t &totalExpanded, size_t &maxClosedFill);

// Runs the A* Algorithm on the given graph from start to goal using the provided heuristic.
// Returns runtime (ms), maximum fringe size, total nodes expanded, and maximum fill (closed set size).
void astar(const Graph &graph, const std::string &start, const std::string &goal,
           std::function<double(const std::string&, const std::string&)> heuristic,
           double &runtime, size_t &maxFringe, size_t &totalExpanded, size_t &maxClosedFill);

#endif // SEARCH_H