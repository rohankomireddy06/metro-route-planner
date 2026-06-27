#include "graph.h"
#include "loader.h"
#include "cli.h"

#include <iostream>
#include <string>
#include <chrono>
#include <algorithm>

// ── Helpers ───────────────────────────────────────────────────────────────────

static std::string trim(const std::string& s) {
    size_t l = s.find_first_not_of(" \t\r\n");
    size_t r = s.find_last_not_of(" \t\r\n");
    return (l == std::string::npos) ? "" : s.substr(l, r - l + 1);
}

// BFS path total travel time: sum direct edge weights along the path
static int bfsPathTime(const Graph& g, const std::vector<int>& path) {
    int t = 0;
    for (size_t i = 0; i + 1 < path.size(); ++i)
        t += g.edgeWeight(path[i], path[i + 1]);
    return t;
}

// ── Prompts ───────────────────────────────────────────────────────────────────

static int promptByName(const Graph& g, const std::string& role) {
    while (true) {
        std::cout << "  " << role << " station name: ";
        std::string name;
        std::getline(std::cin, name);
        name = trim(name);
        int id = g.findByName(name);
        if (id != -1) return id;
        std::cout << "  [!] '" << name << "' not found. Try again.\n";
    }
}

static int promptById(const Graph& g, const std::string& role) {
    while (true) {
        std::cout << "  " << role << " station ID: ";
        std::string tok;
        std::getline(std::cin, tok);
        tok = trim(tok);
        try {
            int id = std::stoi(tok);
            if (g.hasStation(id)) return id;
        } catch (...) {}
        std::cout << "  [!] Invalid ID. Try again.\n";
    }
}

// ── Menu ──────────────────────────────────────────────────────────────────────

static void showMenu() {
    std::cout << "  ┌─────────────────────────────────────┐\n";
    std::cout << "  │  1. Route by station name            │\n";
    std::cout << "  │  2. Route by station ID              │\n";
    std::cout << "  │  3. List all stations                │\n";
    std::cout << "  │  4. About                            │\n";
    std::cout << "  │  0. Exit                             │\n";
    std::cout << "  └─────────────────────────────────────┘\n";
    std::cout << "  Choice: ";
}

// ── Main ──────────────────────────────────────────────────────────────────────

int main() {
    Graph g;

    bool loaded = loadStations(g, "data/stations.csv") &&
                  loadEdges   (g, "data/edges.csv");
    if (!loaded) {
        loadDefaultNetwork(g);
        std::cout << "\n  [INFO] Using built-in 50-station network.\n";
    } else {
        std::cout << "\n  [INFO] Loaded " << g.stationCount()
                  << " stations from CSV.\n";
    }

    printBanner();

    std::string choice;
    while (true) {
        showMenu();
        std::getline(std::cin, choice);
        choice = trim(choice);

        if (choice == "0") {
            std::cout << "\n  Goodbye! Safe travels.\n\n";
            break;
        }

        if (choice == "3") { g.printAllStations(); continue; }

        if (choice == "4") {
            std::cout << "\n  Metro Route Planner v1.0\n"
                      << "  Algorithms : BFS (fewest stops), Dijkstra (min time)\n"
                      << "  Stations   : " << g.stationCount() << "\n\n";
            continue;
        }

        if (choice != "1" && choice != "2") {
            std::cout << "  [!] Invalid choice.\n\n";
            continue;
        }

        int src, dst;
        if (choice == "1") {
            src = promptByName(g, "SOURCE");
            dst = promptByName(g, "DESTINATION");
        } else {
            g.printAllStations();
            src = promptById(g, "SOURCE");
            dst = promptById(g, "DESTINATION");
        }

        if (src == dst) {
            std::cout << "\n  [!] Source and destination are the same.\n\n";
            continue;
        }

        std::cout << "\n  Computing routes...\n";

        // BFS
        auto t1 = std::chrono::high_resolution_clock::now();
        auto bfsPath = g.bfs(src, dst);
        auto t2 = std::chrono::high_resolution_clock::now();
        double bfsMs = std::chrono::duration<double, std::milli>(t2 - t1).count();
        int bfsTime  = bfsPathTime(g, bfsPath);

        // Dijkstra
        auto t3 = std::chrono::high_resolution_clock::now();
        auto [dijPath, dijCost] = g.dijkstra(src, dst);
        auto t4 = std::chrono::high_resolution_clock::now();
        double dijMs = std::chrono::duration<double, std::milli>(t4 - t3).count();

        printPath(g, bfsPath,  "BFS — Fewest Stops",       bfsTime);
        std::cout << "  ⏱  BFS computed in " << bfsMs << " ms\n\n";

        printPath(g, dijPath, "Dijkstra — Fastest Route", dijCost);
        std::cout << "  ⏱  Dijkstra computed in " << dijMs << " ms\n\n";

        if (bfsPath == dijPath)
            std::cout << "  ✓ Both algorithms agree on the same path.\n\n";
        else
            std::cout << "  ℹ Both paths shown — they differ!\n"
                      << "    BFS minimises stops; Dijkstra minimises travel time.\n\n";
    }

    return 0;
}
