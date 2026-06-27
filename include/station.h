#pragma once
#include <string>
#include <vector>

struct Station {
    int id;
    std::string name;
    std::string line;   // metro line colour/name
};

struct Edge {
    int to;
    int travelTime;  // minutes (weight for Dijkstra)
};
