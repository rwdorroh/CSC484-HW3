#include "search.h"
#include <queue>
#include <limits>
#include <chrono>
#include <unordered_map>
#include <unordered_set>

using namespace std;

// --- Dijkstra's Algorithm Implementation ---

struct Node {
    string state;
    double cost; // Accumulated cost from start.
};

struct NodeComparator {
    bool operator()(const Node &a, const Node &b) {
        return a.cost > b.cost;
    }
};

void dijkstra(const Graph &graph, const string &start, const string &goal,
              double &runtime, size_t &maxFringe, size_t &totalExpanded, size_t &maxClosedFill) {
    auto tStart = chrono::high_resolution_clock::now();

    // Map to track the best known cost to each node.
    unordered_map<string, double> dist;
    for (const auto &pair : graph) {
        dist[pair.first] = numeric_limits<double>::infinity();
    }
    dist[start] = 0.0;

    // Priority queue as the open list.
    priority_queue<Node, vector<Node>, NodeComparator> pq;
    pq.push({start, 0.0});
    maxFringe = pq.size();
    totalExpanded = 0;
    maxClosedFill = 0;

    // Explicit closed set to track nodes that have been expanded.
    unordered_set<string> closedSet;

    while (!pq.empty()) {
        Node current = pq.top();
        pq.pop();
        totalExpanded++;

        // Add current node to closed set and update maxClosedFill.
        closedSet.insert(current.state);
        if (closedSet.size() > maxClosedFill) {
            maxClosedFill = closedSet.size();
        }

        if (current.state == goal)
            break;

        // Relax edges.
        for (const auto &edge : graph.at(current.state)) {
            double newCost = current.cost + edge.second;
            if (newCost < dist[edge.first]) {
                dist[edge.first] = newCost;
                pq.push({edge.first, newCost});
                if (pq.size() > maxFringe)
                    maxFringe = pq.size();
            }
        }
    }

    auto tEnd = chrono::high_resolution_clock::now();
    runtime = chrono::duration<double, milli>(tEnd - tStart).count();
}

// --- A* Algorithm Implementation ---

struct AStarNode {
    string state;
    double gCost; // Cost from start to this node.
    double fCost; // gCost + heuristic.
};

struct AStarComparator {
    bool operator()(const AStarNode &a, const AStarNode &b) {
        return a.fCost > b.fCost;
    }
};

void astar(const Graph &graph, const string &start, const string &goal,
           function<double(const string&, const string&)> heuristic,
           double &runtime, size_t &maxFringe, size_t &totalExpanded, size_t &maxClosedFill) {
    auto tStart = chrono::high_resolution_clock::now();

    // Map to track best known cost from start (gScore).
    unordered_map<string, double> gScore;
    for (const auto &pair : graph) {
        gScore[pair.first] = numeric_limits<double>::infinity();
    }
    gScore[start] = 0.0;

    // Priority queue as the open set.
    priority_queue<AStarNode, vector<AStarNode>, AStarComparator> openSet;
    openSet.push({start, 0.0, heuristic(start, goal)});
    maxFringe = openSet.size();
    totalExpanded = 0;
    maxClosedFill = 0;

    // Explicit closed set.
    unordered_set<string> closedSet;

    while (!openSet.empty()) {
        AStarNode current = openSet.top();
        openSet.pop();
        totalExpanded++;

        closedSet.insert(current.state);
        if (closedSet.size() > maxClosedFill)
            maxClosedFill = closedSet.size();

        if (current.state == goal)
            break;

        // Expand neighbors.
        for (const auto &edge : graph.at(current.state)) {
            double tentativeG = current.gCost + edge.second;
            if (tentativeG < gScore[edge.first]) {
                gScore[edge.first] = tentativeG;
                double fCost = tentativeG + heuristic(edge.first, goal);
                openSet.push({edge.first, tentativeG, fCost});
                if (openSet.size() > maxFringe)
                    maxFringe = openSet.size();
            }
        }
    }

    auto tEnd = chrono::high_resolution_clock::now();
    runtime = chrono::duration<double, milli>(tEnd - tStart).count();
}