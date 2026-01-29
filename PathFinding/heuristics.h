#ifndef HEURISTICS_H
#define HEURISTICS_H

#include <string>

// Returns the admissible heuristic: the straight-line (Euclidean) distance between two state capitals (in miles).
double euclideanHeuristic(const std::string &a, const std::string &b);

// Returns an inadmissible heuristic: an inflated version of the Euclidean distance (overestimates by a factor, e.g., 1.5).
double inflatedEuclideanHeuristic(const std::string &a, const std::string &b);

// Cluster heuristic for large graphs (works on vertices named "v0", "v1", ...).
double clusterHeuristic(const std::string &a, const std::string &b);

#endif // HEURISTICS_H