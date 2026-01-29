#ifndef INDOOR_GRAPH_H
#define INDOOR_GRAPH_H

#include <unordered_map>
#include <vector>
#include <string>
#include <utility>
#include <SFML/Graphics.hpp>

// Our graph type: maps a node ID (string) to a vector of (neighbor ID, weight) pairs.
using Graph = std::unordered_map<std::string, std::vector<std::pair<std::string, double>>>;

// Builds a dense indoor graph using a grid-based approach.
Graph buildDenseIndoorGraph();

// Global mapping from node IDs to their positions (used for pathfinding & visualization).
extern std::unordered_map<std::string, sf::Vector2f> indoorNodePositions;

#endif // INDOOR_GRAPH_H