#include "graph.h"
#include <random>
#include <iostream>

Graph buildUSGraph() {
    Graph graph;
    
    // Note: Distances (in miles) are straight-line distances and approximate, not perfect representations
    graph["Alabama"]       = { {"Tennessee", 263.18}, {"Georgia", 145.73}, {"Florida", 179.26}, {"Mississippi", 226.63} };
    graph["Arizona"]       = { {"California", 632.99}, {"Nevada", 423.24}, {"Utah", 303.42}, {"New Mexico", 317.21} };
    graph["Arkansas"]      = { {"Missouri", 173.12}, {"Tennessee", 200.33}, {"Mississippi", 175.25},
                               {"Louisiana", 230.78}, {"Texas", 283.65}, {"Oklahoma", 231.47} };
    graph["California"]    = { {"Oregon", 400.31}, {"Nevada", 243.67}, {"Arizona", 395.12} };
    graph["Colorado"]      = { {"Wyoming", 260.11}, {"Nebraska", 240.58}, {"Kansas", 213.33},
                               {"Oklahoma", 355.72}, {"New Mexico", 324.44}, {"Utah", 275.49} };
    graph["Connecticut"]   = { {"New York", 78.34}, {"Massachusetts", 50.19}, {"Rhode Island", 42.07} };
    graph["Delaware"]      = { {"Maryland", 30.87}, {"Pennsylvania", 60.21}, {"New Jersey", 63.55} };
    graph["Florida"]       = { {"Alabama", 233.49}, {"Georgia", 210.87} };
    graph["Georgia"]       = { {"Florida", 210.87}, {"Alabama", 145.73}, {"Tennessee", 230.15},
                               {"North Carolina", 205.99}, {"South Carolina", 158.78} };
    graph["Idaho"]         = { {"Washington", 420.48}, {"Oregon", 352.34}, {"Nevada", 300.98},
                               {"Utah", 298.56}, {"Wyoming", 256.77}, {"Montana", 195.23} };
    graph["Illinois"]      = { {"Indiana", 160.27}, {"Kentucky", 140.32}, {"Missouri", 254.89},
                               {"Iowa", 193.56}, {"Wisconsin", 161.78} };
    graph["Indiana"]       = { {"Michigan", 105.43}, {"Ohio", 126.65}, {"Kentucky", 92.34},
                               {"Illinois", 160.27} };
    graph["Iowa"]          = { {"Minnesota", 140.98}, {"Wisconsin", 210.44}, {"Illinois", 193.56},
                               {"Missouri", 176.22}, {"Nebraska", 210.33}, {"South Dakota", 230.77} };
    graph["Kansas"]        = { {"Nebraska", 192.98}, {"Missouri", 186.23}, {"Oklahoma", 176.55},
                               {"Colorado", 213.33} };
    graph["Kentucky"]      = { {"Indiana", 92.34}, {"Ohio", 113.89}, {"West Virginia", 76.88},
                               {"Virginia", 112.21}, {"Tennessee", 146.39}, {"Missouri", 180.56},
                               {"Illinois", 140.32} };
    graph["Louisiana"]     = { {"Texas", 270.23}, {"Arkansas", 230.78}, {"Mississippi", 157.22} };
    graph["Maine"]         = { {"New Hampshire", 63.44} };
    graph["Maryland"]      = { {"Virginia", 87.67}, {"West Virginia", 55.34},
                               {"Pennsylvania", 85.78}, {"Delaware", 30.87} };
    graph["Massachusetts"] = { {"New York", 167.88}, {"Rhode Island", 46.12},
                               {"Connecticut", 50.19}, {"New Hampshire", 56.89},
                               {"Vermont", 65.33} };
    graph["Michigan"]      = { {"Ohio", 190.12}, {"Indiana", 105.43}, {"Wisconsin", 146.56} };
    graph["Minnesota"]     = { {"North Dakota", 208.77}, {"South Dakota", 179.99},
                               {"Iowa", 140.98}, {"Wisconsin", 163.12} };
    graph["Mississippi"]   = { {"Tennessee", 150.56}, {"Alabama", 226.63},
                               {"Louisiana", 157.22}, {"Arkansas", 175.25} };
    graph["Missouri"]      = { {"Iowa", 176.22}, {"Illinois", 254.89}, {"Kentucky", 180.56},
                               {"Tennessee", 174.23}, {"Arkansas", 173.12}, {"Oklahoma", 231.47},
                               {"Kansas", 186.23}, {"Nebraska", 192.98} };
    graph["Montana"]       = { {"North Dakota", 222.44}, {"South Dakota", 240.34},
                               {"Wyoming", 145.89}, {"Idaho", 195.23} };
    graph["Nebraska"]      = { {"South Dakota", 154.88}, {"Iowa", 210.33},
                               {"Missouri", 192.98}, {"Kansas", 192.98},
                               {"Colorado", 240.58}, {"Wyoming", 160.78} };
    graph["Nevada"]        = { {"California", 243.67}, {"Oregon", 305.22}, {"Idaho", 300.98},
                               {"Utah", 280.44}, {"Arizona", 423.24} };
    graph["New Hampshire"] = { {"Maine", 63.44}, {"Massachusetts", 56.89}, {"Vermont", 52.12} };
    graph["New Jersey"]    = { {"New York", 70.77}, {"Delaware", 63.55},
                               {"Pennsylvania", 80.12} };
    graph["New Mexico"]    = { {"Arizona", 317.21}, {"Colorado", 324.44},
                               {"Oklahoma", 345.67}, {"Texas", 400.12} };
    graph["New York"]      = { {"New Jersey", 70.77}, {"Pennsylvania", 150.34},
                               {"Massachusetts", 167.88}, {"Connecticut", 78.34},
                               {"Vermont", 110.67}, {"Rhode Island", 108.23} };
    graph["North Carolina"]= { {"Virginia", 142.89}, {"Tennessee", 205.99},
                               {"Georgia", 205.99}, {"South Carolina", 86.22} };
    graph["North Dakota"]  = { {"Minnesota", 208.77}, {"South Dakota", 222.11},
                               {"Montana", 222.44} };
    graph["Ohio"]          = { {"Michigan", 190.12}, {"Indiana", 126.65},
                               {"Kentucky", 113.89}, {"West Virginia", 95.23},
                               {"Pennsylvania", 97.88} };
    graph["Oklahoma"]      = { {"Kansas", 176.55}, {"Missouri", 231.47},
                               {"Arkansas", 231.47}, {"Texas", 220.11},
                               {"New Mexico", 345.67}, {"Colorado", 355.72} };
    graph["Oregon"]        = { {"California", 400.31}, {"Nevada", 305.22},
                               {"Washington", 280.56}, {"Idaho", 352.34} };
    graph["Pennsylvania"]  = { {"New York", 150.34}, {"New Jersey", 80.12},
                               {"Delaware", 60.21}, {"Maryland", 85.78},
                               {"West Virginia", 72.56}, {"Ohio", 97.88} };
    graph["Rhode Island"]  = { {"Massachusetts", 46.12}, {"Connecticut", 42.07},
                               {"New York", 108.23} };
    graph["South Carolina"]= { {"North Carolina", 86.22}, {"Georgia", 158.78} };
    graph["South Dakota"]  = { {"North Dakota", 222.11}, {"Minnesota", 179.99},
                               {"Iowa", 230.77}, {"Nebraska", 154.88},
                               {"Montana", 240.34}, {"Wyoming", 210.11} };
    graph["Tennessee"]     = { {"Kentucky", 146.39}, {"Virginia", 112.21},
                               {"North Carolina", 142.89}, {"Georgia", 230.15},
                               {"Mississippi", 150.56}, {"Arkansas", 200.33},
                               {"Missouri", 174.23} };
    graph["Texas"]         = { {"Oklahoma", 220.11}, {"Arkansas", 283.65},
                               {"Louisiana", 270.23}, {"New Mexico", 400.12} };
    graph["Utah"]          = { {"Nevada", 280.44}, {"Idaho", 298.56},
                               {"Colorado", 275.49}, {"Arizona", 303.42} };
    graph["Vermont"]       = { {"New Hampshire", 52.12}, {"Massachusetts", 65.33},
                               {"New York", 110.67} };
    graph["Virginia"]      = { {"West Virginia", 76.88}, {"Maryland", 87.67},
                               {"North Carolina", 142.89}, {"Kentucky", 112.21},
                               {"Tennessee", 112.45} };
    graph["Washington"]    = { {"Oregon", 280.56}, {"Idaho", 420.48} };
    graph["West Virginia"] = { {"Ohio", 95.23}, {"Pennsylvania", 72.56},
                               {"Maryland", 55.34}, {"Virginia", 76.88},
                               {"Kentucky", 76.88} };
    graph["Wisconsin"]     = { {"Minnesota", 163.12}, {"Iowa", 210.44},
                               {"Illinois", 161.78}, {"Michigan", 146.56} };
    graph["Wyoming"]       = { {"Montana", 145.89}, {"South Dakota", 210.11},
                               {"Nebraska", 160.78}, {"Colorado", 260.11} };

    // Special handling for non-contiguous states:
    graph["Alaska"]        = { {"Washington", 1447.0} };
    graph["Hawaii"]        = { {"California", 2460.0} };  
    
    return graph;
}

Graph buildLargeGraph(int numVertices, int numEdges) {
    Graph graph;
    // First, create all vertices with an empty edge list.
    for (int i = 0; i < numVertices; i++) {
        std::string vertex = "v" + std::to_string(i);
        graph[vertex] = std::vector<std::pair<std::string, double>>();
    }
    
    // Set up random number generation.
    std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> vertexDist(0, numVertices - 1);
    std::uniform_real_distribution<double> weightDist(1.0, 100.0);
    
    int edgesAdded = 0;
    while (edgesAdded < numEdges) {
        int s = vertexDist(rng);
        int t = vertexDist(rng);
        if (s == t) continue; // Skip self-loops.
        std::string source = "v" + std::to_string(s);
        std::string target = "v" + std::to_string(t);
        double weight = weightDist(rng);
        graph[source].push_back({target, weight});
        edgesAdded++;
    }
    
    std::cout << "Large graph built: " << numVertices << " vertices, " << numEdges << " edges." << std::endl;
    return graph;
}
