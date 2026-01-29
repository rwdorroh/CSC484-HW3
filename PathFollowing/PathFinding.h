#ifndef PATHFINDING_H
#define PATHFINDING_H

#include <vector>
#include <string>
#include <functional>
#include "IndoorGraph.h"

// Computes a path from start to goal using A* and the given heuristic.
// Returns a vector of node IDs representing the path.
std::vector<std::string> aStarPath(const Graph &graph, const std::string &start, const std::string &goal,
                                   std::function<double(const std::string&, const std::string&)> heuristic);

#endif // PATHFINDING_H
