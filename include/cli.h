#pragma once
#include "graph.h"
#include <vector>
#include <string>

void printBanner();
void printPath(const Graph& g,
               const std::vector<int>& path,
               const std::string& algo,
               int totalTime);
