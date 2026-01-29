#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <functional>
#include <limits>

#include "SteeringBehaviors.h"
#include "IndoorGraph.h"
#include "PathFollower.h"
#include "PathFinding.h"
#include "heuristics.h"

// Utility to create a "thick line" as a rectangle from start to end, skipping a door gap if needed.
sf::RectangleShape makeWallSegment(const sf::Vector2f &start, const sf::Vector2f &end, float thickness) {
    sf::Vector2f delta = end - start;
    float length = std::sqrt(delta.x * delta.x + delta.y * delta.y);
    float angle = std::atan2(delta.y, delta.x) * 180.f / 3.14159f;

    sf::RectangleShape wall(sf::Vector2f(length, thickness));
    wall.setOrigin(0, thickness / 2.f);
    wall.setPosition(start);
    wall.setRotation(angle);
    wall.setFillColor(sf::Color::Black);
    return wall;
}

// Utility to quantize a click to the nearest node in the graph.
std::string quantizeClick(const sf::Vector2f &clickPos, const std::unordered_map<std::string, sf::Vector2f>& nodes) {
    std::string closest;
    float minDist = std::numeric_limits<float>::max();
    for (const auto &pair : nodes) {
        sf::Vector2f diff = clickPos - pair.second;
        float dist = std::sqrt(diff.x * diff.x + diff.y * diff.y);
        if (dist < minDist) {
            minDist = dist;
            closest = pair.first;
        }
    }
    return closest;
}

int main() {
    sf::RenderWindow window(sf::VideoMode(640,480), "Indoor Pathfinding & Path Following");
    window.setFramerateLimit(60);

    // Build a dense indoor graph (rooms + corridors).
    Graph indoorGraph = buildDenseIndoorGraph();

    // Room1: top-left at (50,50), size = 250x200
    // Room2: top-left at (350,50), size = 250x200
    // Room3: bottom-left at (50,250), size = 250x200

    // Create rectangle shapes for room fills (grey, no outlines).
    sf::RectangleShape room1(sf::Vector2f(250, 200));
    room1.setPosition(50, 50);
    room1.setFillColor(sf::Color(192, 192, 192));

    sf::RectangleShape room2(sf::Vector2f(250, 200));
    room2.setPosition(350, 50);
    room2.setFillColor(sf::Color(192, 192, 192));

    sf::RectangleShape room3(sf::Vector2f(250, 200));
    room3.setPosition(50, 250);
    room3.setFillColor(sf::Color(192, 192, 192));

    // Obstacles (red with black outline).
    sf::RectangleShape obstacle1(sf::Vector2f(50, 50));
    obstacle1.setPosition(150, 70);
    obstacle1.setFillColor(sf::Color::Red);
    obstacle1.setOutlineColor(sf::Color::Black);
    obstacle1.setOutlineThickness(1.f);

    sf::RectangleShape obstacle2(sf::Vector2f(60, 40));
    obstacle2.setPosition(400, 120);
    obstacle2.setFillColor(sf::Color::Red);
    obstacle2.setOutlineColor(sf::Color::Black);
    obstacle2.setOutlineThickness(1.f);

    sf::RectangleShape obstacle3(sf::Vector2f(40, 50));
    obstacle3.setPosition(120, 330);
    obstacle3.setFillColor(sf::Color::Red);
    obstacle3.setOutlineColor(sf::Color::Black);
    obstacle3.setOutlineThickness(1.f);

    // We'll define thick borders (4px) for each room.
    float wallThickness = 4.f;

    // ---------------------------
    // Room1: top-left (50,50), w=250, h=200

    std::vector<sf::RectangleShape> room1Walls;
    // Top edge: (50,50)->(300,50)
    room1Walls.push_back(makeWallSegment({50,50}, {300,50}, wallThickness));
    // Left edge: (50,50)->(50,250)
    room1Walls.push_back(makeWallSegment({50,50}, {50,250}, wallThickness));

    // Bottom edge: door from x=130→170
    room1Walls.push_back(makeWallSegment({50,250}, {130,250}, wallThickness));
    room1Walls.push_back(makeWallSegment({170,250}, {300,250}, wallThickness));

    // Right edge: skip door from y=110→150
    // so top segment: (300,50)->(300,110), bottom segment: (300,150)->(300,250)
    room1Walls.push_back(makeWallSegment({300,50}, {300,110}, wallThickness));
    room1Walls.push_back(makeWallSegment({300,150}, {300,250}, wallThickness));

    // ---------------------------
    // Room2: top-left (350,50), w=250, h=200

    std::vector<sf::RectangleShape> room2Walls;
    // Top edge: (350,50)->(600,50)
    room2Walls.push_back(makeWallSegment({350,50}, {600,50}, wallThickness));
    // Left edge: skip door from y=110→150
    room2Walls.push_back(makeWallSegment({350,50}, {350,110}, wallThickness));
    room2Walls.push_back(makeWallSegment({350,150}, {350,250}, wallThickness));
    // Bottom edge: (350,250)->(600,250)
    room2Walls.push_back(makeWallSegment({350,250}, {600,250}, wallThickness));
    // Right edge: (600,50)->(600,250)
    room2Walls.push_back(makeWallSegment({600,50}, {600,250}, wallThickness));

    // ---------------------------
    // Room3: top-left (50,250), w=250, h=200

    std::vector<sf::RectangleShape> room3Walls;
    // Top edge with door from x=130->170
    room3Walls.push_back(makeWallSegment({50,250}, {130,250}, wallThickness));
    room3Walls.push_back(makeWallSegment({170,250}, {300,250}, wallThickness));
    // Left edge: (50,250)->(50,450)
    room3Walls.push_back(makeWallSegment({50,250}, {50,450}, wallThickness));
    // Right edge: no door, a single segment from (300,250)->(300,450)
    room3Walls.push_back(makeWallSegment({300,250}, {300,450}, wallThickness));
    // Bottom edge: (50,450)->(300,450)
    room3Walls.push_back(makeWallSegment({50,450}, {300,450}, wallThickness));

    // Character initialization.
    Kinematic character;
    character.position = sf::Vector2f(120, 120);
    character.velocity = sf::Vector2f(0, 0);
    character.orientation = 0;
    character.rotation = 0;

    // Load sprite
    sf::Texture characterTexture;
    if (!characterTexture.loadFromFile("boid-sm.png")) {
        std::cerr << "Failed to load boid-sm.png\n";
        return -1;
    }
    sf::Sprite characterSprite;
    characterSprite.setTexture(characterTexture);
    characterSprite.setScale(2.f, 2.f);
    sf::FloatRect spriteBounds = characterSprite.getLocalBounds();
    characterSprite.setOrigin(spriteBounds.width/2.f, spriteBounds.height/2.f);

    // Steering
    ArriveSteering arrive(600.f, 200.f, 10.f, 100.f, 0.1f);
    AlignSteering align(10.f, 90.f, 1.f, 30.f, 0.1f);

    // Path following
    PathFollower* follower = nullptr;
    std::vector<std::string> currentPath;
    sf::VertexArray pathLines(sf::LinesStrip);

    sf::Clock clock;
    while (window.isOpen()) {
        sf::Event event;
        while(window.pollEvent(event)) {
            if(event.type == sf::Event::Closed)
                window.close();
            // On left mouse click, compute path
            if(event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                sf::Vector2f clickPos(event.mouseButton.x, event.mouseButton.y);
                std::string targetId = quantizeClick(clickPos, indoorNodePositions);
                std::string startId = quantizeClick(character.position, indoorNodePositions);
                currentPath = aStarPath(indoorGraph, startId, targetId, indoorEuclideanHeuristic);
                if(follower) delete follower;
                follower = new PathFollower(currentPath);
                pathLines.clear();
                for(const auto &nodeId : currentPath) {
                    sf::Vertex v(indoorNodePositions.at(nodeId), sf::Color::Red);
                    pathLines.append(v);
                }
            }
        }

        float dt = clock.restart().asSeconds();
        if (dt <= 0.f) dt = 0.016f;

        // Follow path if available
        if(follower && !follower->isPathComplete()) {
            sf::Vector2f targetPos = follower->currentTarget();
            Kinematic targetKinematic = {targetPos, 0, character.velocity, 0};
            SteeringData steer = arrive.calculateSteering(character, targetKinematic);
            character.velocity += steer.linear * dt;
            character.position += character.velocity * dt;
            float speed = std::sqrt(character.velocity.x*character.velocity.x + character.velocity.y*character.velocity.y);
            if(speed > 5.f) {
                character.orientation = radToDeg(std::atan2(character.velocity.y, character.velocity.x));
            }
            follower->update(character.position);
        }

        // Update sprite
        characterSprite.setPosition(character.position);
        characterSprite.setRotation(character.orientation);

        // Render
        window.clear(sf::Color::White);

        // Draw room fills
        window.draw(room1);
        window.draw(room2);
        window.draw(room3);

        // Draw obstacles
        window.draw(obstacle1);
        window.draw(obstacle2);
        window.draw(obstacle3);

        // Draw thick walls for each room
        for (auto &w : room1Walls) window.draw(w);
        for (auto &w : room2Walls) window.draw(w);
        for (auto &w : room3Walls) window.draw(w);

        // Draw path
        window.draw(pathLines);

        // Draw character
        window.draw(characterSprite);

        window.display();
    }

    if(follower) delete follower;
    return 0;
}
