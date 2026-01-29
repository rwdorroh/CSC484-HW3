#include "PathFollower.h"
#include "IndoorGraph.h"
#include <cmath>

PathFollower::PathFollower(const std::vector<std::string>& path)
    : waypoints(path), currentIndex(0) {}

bool PathFollower::isPathComplete() const {
    return currentIndex >= waypoints.size();
}

sf::Vector2f PathFollower::currentTarget() const {
    if (!isPathComplete())
        return indoorNodePositions.at(waypoints[currentIndex]);
    return sf::Vector2f();
}

void PathFollower::update(const sf::Vector2f &position, float threshold) {
    if (isPathComplete()) return;
    sf::Vector2f diff = indoorNodePositions.at(waypoints[currentIndex]) - position;
    float dist = std::sqrt(diff.x * diff.x + diff.y * diff.y);
    if (dist < threshold)
        currentIndex++;
}
