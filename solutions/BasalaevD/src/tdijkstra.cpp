// ННГУ, ИИТММ, Курс "Алгоритмы и структуры данных"
//
// tdijkstra.cpp
//
// Copyright (c) Пинежанин Е.С.

#include "tdijkstra.h"
#include <queue>
#include <algorithm>
#include <stdexcept>
#include <limits>

void TDijkstra::compute(int start) {
    const int INF = std::numeric_limits<int>::max();
    int n = graph.size();
    
    dist.assign(n, INF);
    prev.assign(n, -1);
    start_ = start;
    
    // Приоритетная очередь: {расстояние, вершина}
    std::priority_queue<
        std::pair<int, int>,
        std::vector<std::pair<int, int>>,
        std::greater<>
    > pq;
    
    dist[start] = 0;
    pq.push({0, start});
    
    while (!pq.empty()) {
        auto [cur_dist, v] = pq.top();
        pq.pop();
        
        if (cur_dist > dist[v]) continue;
        
        for (const auto& [to, weight] : graph[v]) {
            if (dist[v] != INF && dist[v] + weight < dist[to]) {
                dist[to] = dist[v] + weight;
                prev[to] = v;
                pq.push({dist[to], to});
            }
        }
    }
}

int TDijkstra::getDistance(int v) const {
    const int INF = std::numeric_limits<int>::max();
    if (dist.empty()) return -1;
    if (v < 0 || v >= static_cast<int>(dist.size())) return -1;
    return (dist[v] == INF) ? -1 : dist[v];
}

const std::vector<int>& TDijkstra::getAllDistances() const {
    return dist;
}

std::vector<int> TDijkstra::getPath(int v) const {
    std::vector<int> path;
    
    if (v < 0 || v >= static_cast<int>(dist.size())) return path;
    
    const int INF = std::numeric_limits<int>::max();
    if (dist[v] == INF) return path;
    
    for (int cur = v; cur != -1; cur = prev[cur]) {
        path.push_back(cur);
    }
    std::reverse(path.begin(), path.end());
    return path;
}

bool TDijkstra::isReachable(int v) const {
    const int INF = std::numeric_limits<int>::max();
    if (dist.empty()) return false;
    if (v < 0 || v >= static_cast<int>(dist.size())) return false;
    return dist[v] != INF;
}