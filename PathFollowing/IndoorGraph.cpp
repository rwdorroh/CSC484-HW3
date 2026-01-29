#include "IndoorGraph.h"
#include <sstream>
#include <vector>
#include <string>
#include <iostream>
#include <cmath>

std::unordered_map<std::string, sf::Vector2f> indoorNodePositions;

// Helper: Check if a point is inside a rectangle.
bool pointInRect(const sf::Vector2f &pt, const sf::FloatRect &rect) {
    return rect.contains(pt);
}

// Helper: Euclidean distance between two points.
float euclideanDistance(const sf::Vector2f &a, const sf::Vector2f &b) {
    float dx = a.x - b.x, dy = a.y - b.y;
    return std::sqrt(dx*dx + dy*dy);
}

// Adds grid nodes for a given room (identified by roomLabel) within the rectangle 'room'.
// Skips nodes that fall inside any of the obstacles.
void addNodesForRoom(const std::string &roomLabel, const sf::FloatRect &room,
                     const std::vector<sf::FloatRect>& obstacles,
                     Graph &graph, int &nodeCounter) {
    float spacing = 20.f;
    float margin = 5.f;
    for (float y = room.top + margin; y <= room.top + room.height - margin; y += spacing) {
        for (float x = room.left + margin; x <= room.left + room.width - margin; x += spacing) {
            sf::Vector2f pt(x, y);
            bool insideObstacle = false;
            for (const auto &obs : obstacles) {
                if (pointInRect(pt, obs)) { insideObstacle = true; break; }
            }
            if (insideObstacle) continue;
            std::stringstream ss;
            ss << roomLabel << "_" << nodeCounter++;
            std::string nodeId = ss.str();
            indoorNodePositions[nodeId] = pt;
            graph[nodeId] = std::vector<std::pair<std::string, double>>();
        }
    }
}

// Connects nodes within a room by linking nodes that are within a set threshold.
void connectNodesInRoom(const std::string &roomLabel, Graph &graph) {
    std::vector<std::pair<std::string, sf::Vector2f>> roomNodes;
    for (const auto &pair : indoorNodePositions) {
        if (pair.first.find(roomLabel) == 0)
            roomNodes.push_back(pair);
    }
    float connectThreshold = 25.f;
    for (size_t i = 0; i < roomNodes.size(); ++i) {
        for (size_t j = i+1; j < roomNodes.size(); ++j) {
            float d = euclideanDistance(roomNodes[i].second, roomNodes[j].second);
            if (d <= connectThreshold) {
                graph[roomNodes[i].first].push_back({roomNodes[j].first, d});
                graph[roomNodes[j].first].push_back({roomNodes[i].first, d});
            }
        }
    }
}

Graph buildDenseIndoorGraph() {
    Graph graph;
    indoorNodePositions.clear();
    int nodeCounter = 0;
    
    // Define three rooms.
    sf::FloatRect room1(50, 50, 250, 200);   // Room 1: top-left
    sf::FloatRect room2(350, 50, 250, 200);  // Room 2: top-right
    sf::FloatRect room3(50, 250, 250, 200);  // Room 3: bottom
    
    // Define obstacles.
    std::vector<sf::FloatRect> obstacles;
    obstacles.push_back(sf::FloatRect(150, 70, 50, 50));     // Obstacle in Room 1.
    obstacles.push_back(sf::FloatRect(400, 120, 60, 40));    // Obstacle in Room 2.
    obstacles.push_back(sf::FloatRect(120, 330, 40, 50));    // Obstacle in Room 3.
    
    // Generate nodes for each room.
    addNodesForRoom("R1", room1, obstacles, graph, nodeCounter);
    addNodesForRoom("R2", room2, obstacles, graph, nodeCounter);
    addNodesForRoom("R3", room3, obstacles, graph, nodeCounter);
    
    // Connect nodes within each room.
    connectNodesInRoom("R1", graph);
    connectNodesInRoom("R2", graph);
    connectNodesInRoom("R3", graph);
    
    // Manually add corridor connections:
    // Corridor between Room1 and Room2: Connect a node near (300,120) in Room1 with one near (350,120) in Room2.
    std::string r1_corridor, r2_corridor;
    float bestDist1 = 1e9, bestDist2 = 1e9;
    sf::Vector2f corridorPoint1(300, 120), corridorPoint2(350, 120);
    for (const auto &pair : indoorNodePositions) {
        if (pair.first.find("R1") == 0) {
            float d = euclideanDistance(pair.second, corridorPoint1);
            if (d < bestDist1) { bestDist1 = d; r1_corridor = pair.first; }
        }
        if (pair.first.find("R2") == 0) {
            float d = euclideanDistance(pair.second, corridorPoint2);
            if (d < bestDist2) { bestDist2 = d; r2_corridor = pair.first; }
        }
    }
    if (!r1_corridor.empty() && !r2_corridor.empty()) {
        float d = euclideanDistance(indoorNodePositions[r1_corridor], indoorNodePositions[r2_corridor]);
        graph[r1_corridor].push_back({r2_corridor, d});
        graph[r2_corridor].push_back({r1_corridor, d});
    }
    
    // Corridor between Room1 and Room3: Connect a node near (150,250) in Room1 with one near (150,250) in Room3.
    std::string r1_corridor2, r3_corridor2;
    bestDist1 = 1e9; bestDist2 = 1e9;
    sf::Vector2f corridorPoint3(150, 250);
    for (const auto &pair : indoorNodePositions) {
        if (pair.first.find("R1") == 0) {
            float d = euclideanDistance(pair.second, corridorPoint3);
            if (d < bestDist1) { bestDist1 = d; r1_corridor2 = pair.first; }
        }
        if (pair.first.find("R3") == 0) {
            float d = euclideanDistance(pair.second, corridorPoint3);
            if (d < bestDist2) { bestDist2 = d; r3_corridor2 = pair.first; }
        }
    }
    if (!r1_corridor2.empty() && !r3_corridor2.empty()) {
        float d = euclideanDistance(indoorNodePositions[r1_corridor2], indoorNodePositions[r3_corridor2]);
        graph[r1_corridor2].push_back({r3_corridor2, d});
        graph[r3_corridor2].push_back({r1_corridor2, d});
    }
    
    return graph;
}
