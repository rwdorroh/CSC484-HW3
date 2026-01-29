#ifndef PATH_FOLLOWER_H
#define PATH_FOLLOWER_H

#include <SFML/Graphics.hpp>
#include <vector>
#include <string>

class PathFollower {
public:
    PathFollower(const std::vector<std::string>& path);
    bool isPathComplete() const;
    sf::Vector2f currentTarget() const;
    void update(const sf::Vector2f &position, float threshold = 10.f);
private:
    std::vector<std::string> waypoints;
    size_t currentIndex;
};

#endif // PATH_FOLLOWER_H
