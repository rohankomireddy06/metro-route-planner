#pragma once
#include "station.h"
#include <unordered_map>
#include <vector>
#include <string>

class Graph {
public:
    void addStation(const Station& s);
    void addEdge(int from, int to, int travelTime);

    // BFS  – fewest stops (unweighted)
    std::vector<int> bfs(int src, int dst) const;

    // Dijkstra – minimum travel time, returns {path, totalCost}
    std::pair<std::vector<int>, int> dijkstra(int src, int dst) const;

    // Helpers
    const Station& getStation(int id) const;
    bool hasStation(int id) const;
    int  stationCount() const;
    int  findByName(const std::string& name) const;   // -1 if not found
    void printAllStations() const;

    // Returns the travel time of a direct edge u→v; -1 if not adjacent
    int edgeWeight(int u, int v) const;

private:
    std::unordered_map<int, Station>            stations_;
    std::unordered_map<int, std::vector<Edge>>  adj_;

    std::vector<int> reconstructPath(
        const std::unordered_map<int,int>& parent, int src, int dst) const;
};
