#include "heuristics.h"
#include <cmath>
#include <unordered_map>
#include <stdexcept>

// Structure for coordinates.
struct Coordinate {
    double lat;
    double lon;
};

// Hardcoded coordinates for state capitals (approximate, in degrees)
static std::unordered_map<std::string, Coordinate> capitalCoords = {
    {"Alabama", {32.377716, -86.300568}},
    {"Alaska", {58.3019, -134.4197}},
    {"Arizona", {33.448457, -112.073844}},
    {"Arkansas", {34.746613, -92.288986}},
    {"California", {38.575764, -121.478851}},
    {"Colorado", {39.739236, -104.990251}},
    {"Connecticut", {41.764046, -72.682198}},
    {"Delaware", {39.157307, -75.519722}},
    {"Florida", {30.438118, -84.281296}},
    {"Georgia", {33.749027, -84.388229}},
    {"Hawaii", {21.3069, -157.8583}},
    {"Idaho", {43.613739, -116.237651}},
    {"Illinois", {39.798363, -89.654961}},
    {"Indiana", {39.768623, -86.162643}},
    {"Iowa", {41.586835, -93.625}},
    {"Kansas", {39.048191, -95.677956}},
    {"Kentucky", {38.186722, -84.875374}},
    {"Louisiana", {30.457069, -91.187393}},
    {"Maine", {44.307167, -69.781693}},
    {"Maryland", {38.978445, -76.492183}},
    {"Massachusetts", {42.358162, -71.063698}},
    {"Michigan", {42.7335, -84.5555}},
    {"Minnesota", {44.9537, -93.0900}},
    {"Mississippi", {32.298757, -90.18481}},
    {"Missouri", {38.576702, -92.173516}},
    {"Montana", {46.595805, -112.027031}},
    {"Nebraska", {40.813616, -96.702596}},
    {"Nevada", {39.163798, -119.767403}},
    {"New Hampshire", {43.206898, -71.537994}},
    {"New Jersey", {40.220596, -74.769913}},
    {"New Mexico", {35.686975, -105.937799}},
    {"New York", {42.652843, -73.757874}},
    {"North Carolina", {35.78043, -78.639099}},
    {"North Dakota", {46.808327, -100.783739}},
    {"Ohio", {39.961176, -82.998794}},
    {"Oklahoma", {35.467560, -97.516426}},
    {"Oregon", {44.9429, -123.0351}},
    {"Pennsylvania", {40.264378, -76.883598}},
    {"Rhode Island", {41.830914, -71.414963}},
    {"South Carolina", {34.000710, -81.034814}},
    {"South Dakota", {44.367031, -100.346405}},
    {"Tennessee", {36.16581, -86.784241}},
    {"Texas", {30.27467, -97.740349}},
    {"Utah", {40.777477, -111.888237}},
    {"Vermont", {44.262436, -72.580536}},
    {"Virginia", {37.538857, -77.43364}},
    {"Washington", {47.035805, -122.905014}},
    {"West Virginia", {38.336246, -81.612328}},
    {"Wisconsin", {43.074684, -89.384445}},
    {"Wyoming", {41.140259, -104.820236}}
};

static double deg2rad(double deg) {
    return deg * M_PI / 180.0;
}

// Admissible heuristic: Euclidean (great-circle approximation) distance.
// Earth's radius is approximately 3959 miles.
double euclideanHeuristic(const std::string &a, const std::string &b) {
    if (capitalCoords.find(a) == capitalCoords.end() ||
        capitalCoords.find(b) == capitalCoords.end())
        throw std::runtime_error("State not found in coordinate map.");

    Coordinate ca = capitalCoords[a];
    Coordinate cb = capitalCoords[b];

    double lat1 = deg2rad(ca.lat);
    double lon1 = deg2rad(ca.lon);
    double lat2 = deg2rad(cb.lat);
    double lon2 = deg2rad(cb.lon);

    double dlat = lat2 - lat1;
    double dlon = lon2 - lon1;
    double distanceRadians = std::sqrt(dlat * dlat + dlon * dlon);

    return distanceRadians * 3959.0;
}

// Inadmissible heuristic: An inflated version of the Euclidean distance.
// Here we multiply by a factor (e.g., 1.5) to deliberately overestimate.
double inflatedEuclideanHeuristic(const std::string &a, const std::string &b) {
    double baseDistance = euclideanHeuristic(a, b);
    return 1.5 * baseDistance;
}

// Cluster heuristic for large graphs
// For our large graph, vertices are named "v0", "v1", ..., so we can group them into clusters.
// Here we assume a fixed cluster size (e.g., 1000 vertices per cluster) and an estimated average cost
// between clusters. The heuristic is the absolute difference in cluster indices times that average cost.
double clusterHeuristic(const std::string &a, const std::string &b) {
    const int clusterSize = 1000;       // Number of vertices per cluster (adjust as needed)
    const double clusterSpacing = 50.0;   // Estimated average cost between clusters

    // Extract numeric index from vertex name (assumes vertices are named like "v123").
    int indexA = std::stoi(a.substr(1));
    int indexB = std::stoi(b.substr(1));
    
    int clusterA = indexA / clusterSize;
    int clusterB = indexB / clusterSize;
    
    return std::abs(clusterA - clusterB) * clusterSpacing;
}