#include "cli.h"
#include "graph.h"
#include <iostream>
#include <iomanip>
#include <vector>
#include <string>

void printBanner() {
    std::cout << "\n";
    std::cout << "  +======================================================+\n";
    std::cout << "  |          METRO ROUTE PLANNER  v1.0                   |\n";
    std::cout << "  |   BFS (fewest stops)  *  Dijkstra (fastest time)     |\n";
    std::cout << "  +======================================================+\n\n";
}

void printPath(const Graph& g,
               const std::vector<int>& path,
               const std::string& algo,
               int totalTime) {

    if (path.empty()) {
        std::cout << "\n  [!] No route found.\n";
        return;
    }

    std::cout << "\n  [ " << algo << " ]\n";
    std::cout << "  " << std::string(50, '-') << "\n";

    for (size_t i = 0; i < path.size(); ++i) {
        const auto& s = g.getStation(path[i]);
        if (i == 0)
            std::cout << "  [START] ";
        else if (i + 1 == path.size())
            std::cout << "  [ END ] ";
        else
            std::cout << "     --> ";

        std::cout << std::setw(26) << std::left << s.name
                  << " (" << s.line << " Line)\n";
    }

    std::cout << "  " << std::string(50, '-') << "\n";
    std::cout << "  Stops : " << (path.size() - 1) << "\n";
    if (totalTime > 0)
        std::cout << "  Time  : " << totalTime << " min\n";
    std::cout << "\n";
}
