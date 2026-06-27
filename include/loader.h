#pragma once
#include "graph.h"
#include <string>

// Loads stations and connections from a CSV file into the graph.
// Station CSV format  : id,name,line
// Edge CSV format     : from_id,to_id,travel_time_minutes
bool loadStations(Graph& g, const std::string& filepath);
bool loadEdges   (Graph& g, const std::string& filepath);

// Fallback: hard-coded 50-station network if files are absent
void loadDefaultNetwork(Graph& g);
