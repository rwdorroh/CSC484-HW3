#include <iostream>
#include <string>
#include "graph.h"
#include "search.h"
#include "heuristics.h"
#include <functional>

using namespace std;

int main(int argc, char* argv[]) {
    // First argument: algorithm ("dijkstra" or "astar").
    string algorithm = (argc >= 2) ? argv[1] : "astar";
    
    // Second argument: heuristic type for A* ("admissible", "inadmissible", "cluster").
    string heuristicType = (argc >= 3) ? argv[2] : "inadmissible";
    
    // Third argument: graph type ("US" for small US graph or "large" for a large random graph).
    string graphType = (argc >= 4) ? argv[3] : "US";

    Graph graph;
    string start, goal;
    
    if (graphType == "large") {
        int numVertices = 50000; // e.g., 50,000 vertices
        int numEdges = 200000;   // e.g., 200,000 edges
        cout << "Building large graph: " << numVertices << " vertices, " << numEdges << " edges." << endl;
        graph = buildLargeGraph(numVertices, numEdges);
        start = "v0";
        goal = "v" + std::to_string(numVertices - 1);
    } else {
        graph = buildUSGraph();
        start = "New York";
        goal = "Hawaii";
    }

    double runtime = 0.0;
    size_t maxFringe = 0;
    size_t totalExpanded = 0;
    size_t maxClosedFill = 0;

    if (algorithm == "dijkstra") {
        dijkstra(graph, start, goal, runtime, maxFringe, totalExpanded, maxClosedFill);
        cout << "Dijkstra's Algorithm:" << endl;
    } else if (algorithm == "astar") {
        std::function<double(const string&, const string&)> chosenHeuristic;
        if (heuristicType == "admissible") {
            chosenHeuristic = euclideanHeuristic;
            cout << "A* Algorithm with Admissible Heuristic (Euclidean):" << endl;
        } else if (heuristicType == "inadmissible") {
            chosenHeuristic = inflatedEuclideanHeuristic;
            cout << "A* Algorithm with Inadmissible Heuristic (Inflated Euclidean):" << endl;
        } else if (heuristicType == "cluster") {
            chosenHeuristic = clusterHeuristic;
            cout << "A* Algorithm with Cluster Heuristic:" << endl;
        } else {
            cerr << "Unknown heuristic flag: " << heuristicType << endl;
            return 1;
        }
        astar(graph, start, goal, chosenHeuristic, runtime, maxFringe, totalExpanded, maxClosedFill);
    } else {
        cerr << "Unknown algorithm flag: " << algorithm << endl;
        return 1;
    }

    cout << "Runtime (ms): " << runtime << endl;
    cout << "Max fringe size: " << maxFringe << endl;
    cout << "Total nodes expanded: " << totalExpanded << endl;
    cout << "Max fill (closed set size): " << maxClosedFill << endl;

    return 0;
}