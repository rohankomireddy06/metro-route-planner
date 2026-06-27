#include "graph.h"
#include <stdexcept>
#include <iostream>
#include <iomanip>
#include <queue>
#include <unordered_set>
#include <climits>
#include <algorithm>

// ── Station management ────────────────────────────────────────────────────────

void Graph::addStation(const Station& s) {
    stations_[s.id] = s;
    if (adj_.find(s.id) == adj_.end()) adj_[s.id] = {};
}

void Graph::addEdge(int from, int to, int travelTime) {
    adj_[from].push_back({to,   travelTime});
    adj_[to  ].push_back({from, travelTime});
}

const Station& Graph::getStation(int id) const {
    auto it = stations_.find(id);
    if (it == stations_.end())
        throw std::out_of_range("Unknown station id: " + std::to_string(id));
    return it->second;
}

bool Graph::hasStation(int id) const { return stations_.count(id) > 0; }
int  Graph::stationCount()     const { return (int)stations_.size(); }

int Graph::findByName(const std::string& name) const {
    for (auto& [id, s] : stations_)
        if (s.name == name) return id;
    return -1;
}

int Graph::edgeWeight(int u, int v) const {
    auto it = adj_.find(u);
    if (it == adj_.end()) return -1;
    for (auto& e : it->second)
        if (e.to == v) return e.travelTime;
    return -1;
}

void Graph::printAllStations() const {
    std::cout << "\n  " << std::setw(4) << "ID"
              << "  " << std::setw(28) << std::left << "Station"
              << "  Line\n";
    std::cout << "  " << std::string(52, '-') << "\n";
    // print sorted by ID
    std::vector<int> ids;
    for (auto& [id,_] : stations_) ids.push_back(id);
    std::sort(ids.begin(), ids.end());
    for (int id : ids) {
        const auto& s = stations_.at(id);
        std::cout << "  " << std::setw(4) << std::right << id
                  << "  " << std::setw(28) << std::left  << s.name
                  << "  " << s.line << "\n";
    }
    std::cout << "\n";
}

// ── Path reconstruction ───────────────────────────────────────────────────────

std::vector<int> Graph::reconstructPath(
        const std::unordered_map<int,int>& parent, int src, int dst) const {

    std::vector<int> path;
    if (parent.find(dst) == parent.end() && dst != src) return path;

    for (int cur = dst; cur != -1; cur = parent.at(cur))
        path.push_back(cur);

    std::reverse(path.begin(), path.end());
    return path;
}

// ── BFS ───────────────────────────────────────────────────────────────────────

std::vector<int> Graph::bfs(int src, int dst) const {
    if (!hasStation(src) || !hasStation(dst)) return {};
    if (src == dst) return {src};

    std::unordered_map<int,int> parent;
    std::unordered_set<int>     visited;
    std::queue<int>             q;

    parent[src] = -1;
    visited.insert(src);
    q.push(src);

    while (!q.empty()) {
        int cur = q.front(); q.pop();
        if (cur == dst) break;
        for (auto& e : adj_.at(cur)) {
            if (!visited.count(e.to)) {
                visited.insert(e.to);
                parent[e.to] = cur;
                q.push(e.to);
            }
        }
    }
    return reconstructPath(parent, src, dst);
}

// ── Dijkstra ──────────────────────────────────────────────────────────────────

std::pair<std::vector<int>, int> Graph::dijkstra(int src, int dst) const {
    if (!hasStation(src) || !hasStation(dst)) return {{}, -1};
    if (src == dst) return {{src}, 0};

    using P = std::pair<int,int>;
    std::priority_queue<P, std::vector<P>, std::greater<P>> pq;

    std::unordered_map<int,int> dist, parent;
    for (auto& [id,_] : stations_) dist[id] = INT_MAX;
    dist[src]   = 0;
    parent[src] = -1;
    pq.push({0, src});

    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d > dist[u]) continue;
        if (u == dst)    break;
        for (auto& e : adj_.at(u)) {
            int nd = dist[u] + e.travelTime;
            if (nd < dist[e.to]) {
                dist[e.to]   = nd;
                parent[e.to] = u;
                pq.push({nd, e.to});
            }
        }
    }

    auto path = reconstructPath(parent, src, dst);
    int cost  = path.empty() ? -1 : dist[dst];
    return {path, cost};
}
