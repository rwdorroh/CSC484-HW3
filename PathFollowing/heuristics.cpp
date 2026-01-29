#include "heuristics.h"
#include "IndoorGraph.h"
#include <SFML/Graphics.hpp>
#include <cmath>
#include <stdexcept>

double indoorEuclideanHeuristic(const std::string &a, const std::string &b) {
    if (indoorNodePositions.find(a) == indoorNodePositions.end() ||
        indoorNodePositions.find(b) == indoorNodePositions.end())
        throw std::runtime_error("Node not found in indoorNodePositions.");
    
    sf::Vector2f posA = indoorNodePositions.at(a);
    sf::Vector2f posB = indoorNodePositions.at(b);
    float dx = posA.x - posB.x;
    float dy = posA.y - posB.y;
    return std::sqrt(dx*dx + dy*dy);
}
