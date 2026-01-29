#include "PathFinding.h"
#include <queue>
#include <limits>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>
#include <stdexcept>

struct AStarNode {
    std::string state;
    double gCost;
    double fCost;
};

struct AStarComparator {
    bool operator()(const AStarNode &a, const AStarNode &b) {
        return a.fCost > b.fCost;
    }
};

std::vector<std::string> aStarPath(const Graph &graph, const std::string &start, const std::string &goal,
                                   std::function<double(const std::string&, const std::string&)> heuristic) {
    std::unordered_map<std::string, double> gScore;
    std::unordered_map<std::string, std::string> cameFrom;
    for (const auto &pair : graph) {
        gScore[pair.first] = std::numeric_limits<double>::infinity();
    }
    gScore[start] = 0.0;
    
    std::priority_queue<AStarNode, std::vector<AStarNode>, AStarComparator> openSet;
    openSet.push({start, 0.0, heuristic(start, goal)});
    
    std::unordered_set<std::string> closedSet;
    
    while (!openSet.empty()) {
        AStarNode current = openSet.top();
        openSet.pop();
        
        if (current.state == goal) {
            std::vector<std::string> path;
            std::string curr = goal;
            while (curr != start) {
                path.push_back(curr);
                curr = cameFrom[curr];
            }
            path.push_back(start);
            std::reverse(path.begin(), path.end());
            return path;
        }
        
        closedSet.insert(current.state);
        
        for (const auto &edge : graph.at(current.state)) {
            std::string neighbor = edge.first;
            double tentativeG = current.gCost + edge.second;
            
            if (closedSet.find(neighbor) != closedSet.end() && tentativeG >= gScore[neighbor])
                continue;
            
            if (tentativeG < gScore[neighbor]) {
                cameFrom[neighbor] = current.state;
                gScore[neighbor] = tentativeG;
                double fCost = tentativeG + heuristic(neighbor, goal);
                openSet.push({neighbor, tentativeG, fCost});
            }
        }
    }
    
    return std::vector<std::string>(); // no path found
}
