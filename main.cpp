#include <iostream>
#include <vector>
#include <queue>
#include <limits>
#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <functional>
#include <utility>

using namespace std;




// Directed graph edge
struct Edge {
    int destination;
    double distance;

    // Augmented fields
    double speedLimit;
    double trafficFactor;
    double tollCost;
    bool isClosed;
};


enum class RouteType {
    SHORTEST,
    FASTEST,
    CHEAPEST
};


struct Route {
    vector<int> path;
    double totalDistance = 0;
    double totalTime = 0;
    double totalCost = 0;
    bool found = false;
};

class Graph {
private:
    int numVertices;
    vector<vector<Edge>> adjList;

    double calculateWeight(const Edge& edge, RouteType type) const;

    Route dijkstra(int source, int destination, RouteType type) const;

public:
    Graph(int numVertices);

    void addRoad(int source, int destination,
                 double distance, double speedLimit,
                 double tollCost = 0.0);

    bool updateTraffic(int source, int destination,
                       double trafficFactor);

    bool closeRoad(int source, int destination);

    bool openRoad(int source, int destination);

    Route findShortestRoute(int source, int destination) const;

    Route findFastestRoute(int source, int destination) const;

    Route findCheapestRoute(int source, int destination) const;

    void displayGraph() const;
};

/*
Private Method Implementations
*/
double Graph::calculateWeight(const Edge& edge, RouteType type) const
{
    constexpr double FUEL_COST_PER_KM = 500;  // in UZS

    if (type == RouteType::SHORTEST) {
        return edge.distance;
    }
    else if (type == RouteType::FASTEST) {
        return (edge.distance / edge.speedLimit) * edge.trafficFactor * 60;
    }
    else if (type == RouteType::CHEAPEST) {
        return edge.distance * FUEL_COST_PER_KM + edge.tollCost;
    }

    return numeric_limits<double>::infinity();
}



Route Graph::dijkstra(int s, int d, RouteType type) const {
    // The public find...Route methods already validate s and d.
    Route route;
    const double INF = numeric_limits<double>::infinity();

    vector<double> bestWeight(numVertices, INF);
    vector<int> parent(numVertices, -1);

    // Remember the exact road used to reach each vertex.
    vector<const Edge*> incomingEdge(numVertices, nullptr);

    using State = pair<double, int>; // {weight from source, vertex}
    priority_queue<State, vector<State>, greater<State>> pq;

    bestWeight[s] = 0.0;
    pq.push({0.0, s});

    while (!pq.empty()) {
        const double currentWeight = pq.top().first;
        const int u = pq.top().second;
        pq.pop();

        // A better route was found after this entry was inserted.
        if (currentWeight > bestWeight[u]) {
            continue;
        }

        // The destination's minimum weight is now final.
        if (u == d) {
            break;
        }

        for (const Edge& edge : adjList[u]) {
            if (edge.isClosed) {
                continue;
            }

            const int v = edge.destination;
            const double newWeight =
                currentWeight + calculateWeight(edge, type);

            // Relax the edge.
            if (newWeight < bestWeight[v]) {
                bestWeight[v] = newWeight;
                parent[v] = u;
                incomingEdge[v] = &edge;

                pq.push({newWeight, v});
            }
        }
    }

    // No route reaches the destination.
    if (bestWeight[d] == INF) {
        return route; // found remains false
    }

    // Walk backward from destination to source.
    for (int v = d; v != s; v = parent[v]) {
        route.path.push_back(v);

        const Edge& edge = *incomingEdge[v];
        route.totalDistance += edge.distance;
        route.totalTime += calculateWeight(edge, RouteType::FASTEST);
        route.totalCost += calculateWeight(edge, RouteType::CHEAPEST);
    }

    route.path.push_back(s);
    reverse(route.path.begin(), route.path.end());

    route.found = true;
    return route;
}







/*
Public Method Implementations
*/
Graph::Graph(int numV) : numVertices(numV) {
    if (numV < 0) {
        throw invalid_argument("Number of vertices cannot be negative");
    }

    adjList.resize(numV);
}


// create an edge and add it to the adjacency list
void Graph::addRoad(int s, int d, double dist, double speedLim, double tollCost) {
    if (s < 0 || s >= numVertices ||
        d < 0 || d >= numVertices) {
        throw invalid_argument("Invalid source or destination");
    }

    if (!isfinite(dist) || dist < 0.0 ||
        !isfinite(speedLim) || speedLim <= 0.0 ||
        !isfinite(tollCost) || tollCost < 0.0) {
        throw invalid_argument("Invalid road distance, speed, or toll");
    }
        
    Edge e;

    e.destination = d;
    e.distance = dist;
    e.isClosed = false;
    e.speedLimit = speedLim;
    e.tollCost = tollCost;
    e.trafficFactor = 1.0;

    adjList[s].push_back(e);
}


bool Graph::updateTraffic(int s, int d, double traffFactor) {
    if (s < 0 || s >= numVertices || 
        d < 0 || d >= numVertices) {
            return false;
    }

    if (!isfinite(traffFactor) || traffFactor <= 1) {
        return false;
    }

    for (Edge& dest : adjList[s]) {
        if (dest.destination == d) {
            dest.trafficFactor = traffFactor;
            return true;            
        }
    }
    return false;
}



bool Graph::closeRoad(int s, int d) {
    if (s < 0 || s >= numVertices ||
        d < 0 || d >= numVertices) {
            return false;
    }
    
    for (Edge& dest : adjList[s]) {
        if (dest.destination == d) {
            dest.isClosed = true;
            return true;
        }
    }

    return false;
}


bool Graph::openRoad(int s, int d) {
    if (s < 0 || s >= numVertices ||
        d < 0 || d >= numVertices) {
            return false;
    }
    
    for (Edge& dest : adjList[s]) {
        if (dest.destination == d) {
            dest.isClosed = false;
            return true;
        }
    }

    return false;   
}


Route Graph::findShortestRoute(int s, int d) const
{
    if (s < 0 || s >= numVertices || 
        d < 0 || d >= numVertices) {
            throw invalid_argument("Invalid source or destination");
    }

    return dijkstra(s, d, RouteType::SHORTEST);
}


Route Graph::findFastestRoute(int s, int d) const
{
    if (s < 0 || s >= numVertices || 
        d < 0 || d >= numVertices) {
            throw invalid_argument("Invalid source or destination");
    }

    return dijkstra(s, d, RouteType::FASTEST);
}


Route Graph::findCheapestRoute(int s, int d) const
{
    if (s < 0 || s >= numVertices || 
        d < 0 || d >= numVertices) {
            throw invalid_argument("Invalid source or destination");
    }

    return dijkstra(s, d, RouteType::CHEAPEST);
}



void Graph::displayGraph() const {
    for (int u = 0; u < numVertices; u++) {
        cout << "Intersection " << u << ":\n";

        for (const Edge& edge : adjList[u]) {
            cout << "  -> " << edge.destination
                 << " | Distance: " << edge.distance << " km"
                 << " | Speed limit: " << edge.speedLimit << " km/h"
                 << " | Traffic: " << edge.trafficFactor
                 << " | Toll: " << edge.tollCost << " UZS"
                 << " | Status: "
                 << (edge.isClosed ? "Closed" : "Open")
                 << '\n';
        }

        cout << '\n';
    }
}


void displayRoute(const Route& route) {
    if (!route.found) {
        cout << "No available route found.\n";
        return;
    }

    cout << "Path: ";

    for (size_t i = 0; i < route.path.size(); i++) {
        cout << route.path[i];

        if (i + 1 < route.path.size()) {
            cout << " -> ";
        }
    }

    cout << '\n';

    cout << "Total distance: "
         << route.totalDistance << " km\n";

    cout << "Estimated travel time: "
         << route.totalTime << " minutes\n";

    cout << "Estimated cost: "
         << route.totalCost << " UZS\n";
}


int main() {
    Graph city(5);

    // Route A: Shortest but has expensive tolls.
    city.addRoad(0, 1, 3, 30, 3000);
    city.addRoad(1, 4, 3, 30, 3000);

    // Route B: Fastest but longer.
    city.addRoad(0, 2, 5, 100, 1000);
    city.addRoad(2, 4, 5, 100, 1000);

    // Route C: Cheapest, with no tolls.
    city.addRoad(0, 3, 4, 40);
    city.addRoad(3, 4, 4, 40);

    cout << "=== SHORTEST ROUTE ===\n";
    displayRoute(city.findShortestRoute(0, 4));

    cout << "\n=== FASTEST ROUTE ===\n";
    displayRoute(city.findFastestRoute(0, 4));

    cout << "\n=== CHEAPEST ROUTE ===\n";
    displayRoute(city.findCheapestRoute(0, 4));

    cout << "\n=== HEAVY TRAFFIC ===\n";

    city.updateTraffic(0, 2, 4.0);
    city.updateTraffic(2, 4, 4.0);

    displayRoute(city.findFastestRoute(0, 4));


    cout << "\n=== ROAD CLOSURE ===\n";

    city.closeRoad(0, 1);

    displayRoute(city.findShortestRoute(0, 4));


    cout << "\n=== ROAD REOPENING ===\n";

    city.openRoad(0, 1);

    displayRoute(city.findShortestRoute(0, 4));


    cout << "\n=== UNREACHABLE DESTINATION ===\n";

    displayRoute(city.findShortestRoute(4, 0));



    return 0;
}