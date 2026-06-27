#include "loader.h"
#include <fstream>
#include <sstream>
#include <iostream>

// ── CSV loaders ──────────────────────────────────────────────────────────────

bool loadStations(Graph& g, const std::string& filepath) {
    std::ifstream f(filepath);
    if (!f.is_open()) return false;

    std::string line;
    std::getline(f, line);   // skip header
    while (std::getline(f, line)) {
        if (line.empty()) continue;
        std::istringstream ss(line);
        std::string tok;
        Station s;
        std::getline(ss, tok, ','); s.id   = std::stoi(tok);
        std::getline(ss, tok, ','); s.name = tok;
        std::getline(ss, tok, ','); s.line = tok;
        g.addStation(s);
    }
    return true;
}

bool loadEdges(Graph& g, const std::string& filepath) {
    std::ifstream f(filepath);
    if (!f.is_open()) return false;

    std::string line;
    std::getline(f, line);   // skip header
    while (std::getline(f, line)) {
        if (line.empty()) continue;
        std::istringstream ss(line);
        std::string tok;
        int from, to, t;
        std::getline(ss, tok, ','); from = std::stoi(tok);
        std::getline(ss, tok, ','); to   = std::stoi(tok);
        std::getline(ss, tok, ','); t    = std::stoi(tok);
        g.addEdge(from, to, t);
    }
    return true;
}

// ── default 50-station network ───────────────────────────────────────────────
// Four lines: Red (1-13), Blue (14-26), Green (27-39), Yellow (40-50)
// Interchange stations where lines cross share connections between lines.

void loadDefaultNetwork(Graph& g) {

    // -- Red Line --
    const std::vector<std::pair<int,std::string>> red = {
        {1,"Central"},{2,"Riverside"},{3,"Parkway"},{4,"Elm Street"},
        {5,"North Gate"},{6,"Westfield"},{7,"Lakeside"},{8,"Hillcrest"},
        {9,"Sunset"},{10,"Maple Ave"},{11,"Oakwood"},{12,"Birchwood"},
        {13,"Redwood Terminal"}
    };
    for (auto& [id,name] : red) g.addStation({id, name, "Red"});

    // -- Blue Line --
    const std::vector<std::pair<int,std::string>> blue = {
        {14,"Airport"},{15,"Harbor"},{16,"Docklands"},{17,"City Hall"},
        {18,"Grand Plaza"},{19,"University"},{20,"Museum"},
        {21,"Stadium"},{22,"Eastgate"},{23,"Tech Park"},
        {24,"Innovation Hub"},{25,"Riverside East"},{26,"Blue Terminal"}
    };
    for (auto& [id,name] : blue) g.addStation({id, name, "Blue"});

    // -- Green Line --
    const std::vector<std::pair<int,std::string>> green = {
        {27,"Forest Park"},{28,"Botanical Garden"},{29,"Zoo"},
        {30,"Sports Complex"},{31,"Convention Ctr"},{32,"Old Town"},
        {33,"Arts District"},{34,"Financial Dist"},{35,"Chinatown"},
        {36,"Little Italy"},{37,"Waterfront"},{38,"Marina"},
        {39,"Green Terminal"}
    };
    for (auto& [id,name] : green) g.addStation({id, name, "Green"});

    // -- Yellow Line --
    const std::vector<std::pair<int,std::string>> yellow = {
        {40,"North Terminal"},{41,"Suburbs North"},{42,"Orchard"},
        {43,"Garden City"},{44,"Midtown"},{45,"Downtown"},
        {46,"Southgate"},{47,"Industrial Zone"},{48,"Cargo Hub"},
        {49,"Expo Centre"},{50,"South Terminal"}
    };
    for (auto& [id,name] : yellow) g.addStation({id, name, "Yellow"});

    // ── Red Line edges ────────────────────────────────────────────────────────
    const std::vector<std::tuple<int,int,int>> redEdges = {
        {1,2,3},{2,3,4},{3,4,3},{4,5,5},{5,6,4},{6,7,3},
        {7,8,4},{8,9,3},{9,10,4},{10,11,3},{11,12,5},{12,13,4}
    };
    for (auto& [a,b,t] : redEdges) g.addEdge(a,b,t);

    // ── Blue Line edges ───────────────────────────────────────────────────────
    const std::vector<std::tuple<int,int,int>> blueEdges = {
        {14,15,5},{15,16,3},{16,17,4},{17,18,3},{18,19,5},{19,20,3},
        {20,21,4},{21,22,3},{22,23,4},{23,24,5},{24,25,3},{25,26,4}
    };
    for (auto& [a,b,t] : blueEdges) g.addEdge(a,b,t);

    // ── Green Line edges ──────────────────────────────────────────────────────
    const std::vector<std::tuple<int,int,int>> greenEdges = {
        {27,28,4},{28,29,3},{29,30,5},{30,31,3},{31,32,4},{32,33,3},
        {33,34,4},{34,35,3},{35,36,4},{36,37,3},{37,38,5},{38,39,4}
    };
    for (auto& [a,b,t] : greenEdges) g.addEdge(a,b,t);

    // ── Yellow Line edges ─────────────────────────────────────────────────────
    const std::vector<std::tuple<int,int,int>> yellowEdges = {
        {40,41,5},{41,42,4},{42,43,3},{43,44,4},{44,45,3},{45,46,4},
        {46,47,5},{47,48,3},{48,49,4},{49,50,5}
    };
    for (auto& [a,b,t] : yellowEdges) g.addEdge(a,b,t);

    // ── Interchange / cross-line connections ──────────────────────────────────
    // Red ↔ Blue: Central (1) ↔ City Hall (17)
    g.addEdge(1, 17, 2);
    // Red ↔ Green: Parkway (3) ↔ Old Town (32)
    g.addEdge(3, 32, 2);
    // Red ↔ Yellow: Westfield (6) ↔ Midtown (44)
    g.addEdge(6, 44, 2);
    // Blue ↔ Green: Grand Plaza (18) ↔ Convention Ctr (31)
    g.addEdge(18, 31, 2);
    // Blue ↔ Yellow: University (19) ↔ Downtown (45)
    g.addEdge(19, 45, 2);
    // Green ↔ Yellow: Financial Dist (34) ↔ Southgate (46)
    g.addEdge(34, 46, 2);
    // Extra cross connections for richer routing
    g.addEdge(7,  27, 3);  // Lakeside ↔ Forest Park
    g.addEdge(21, 30, 3);  // Stadium ↔ Sports Complex
    g.addEdge(13, 50, 4);  // Redwood Terminal ↔ South Terminal
    g.addEdge(14, 40, 3);  // Airport ↔ North Terminal
}
