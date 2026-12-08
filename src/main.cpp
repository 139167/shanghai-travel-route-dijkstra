#include <algorithm>
#include <climits>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>

using namespace std;

using Graph = vector<vector<pair<int, int>>>;  // 邻接表：graph[u] = {(v, w), ...}

// Dijkstra：返回各点最短距离，同时通过 prev 回填最短路径树
vector<int> dijkstra(const Graph &graph, int source, vector<int> &prev) {
    const int n = static_cast<int>(graph.size());
    const int INF = INT_MAX;

    vector<int> dist(n, INF);
    prev.assign(n, -1);
    dist[source] = 0;

    // 小根堆，存 (距离, 顶点)
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    pq.push({0, source});

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();

        // 过期条目：堆里可能残留同一顶点的旧距离
        if (d > dist[u]) continue;

        for (const auto &[v, w] : graph[u]) {
            if (dist[u] == INF) continue;
            long long candidate = 1LL * dist[u] + w;
            if (candidate < dist[v]) {
                dist[v] = static_cast<int>(candidate);
                prev[v] = u;
                pq.push({dist[v], v});
            }
        }
    }
    return dist;
}

// 从 prev 数组回溯出 source -> target 的路径
vector<int> get_shortest_path(const vector<int> &prev, int target) {
    vector<int> path;
    // 用步数上限兜底，避免 prev 里出现环时死循环
    for (int step = 0; step <= static_cast<int>(prev.size()); ++step) {
        if (target < 0) break;
        path.push_back(target);
        target = prev[target];
    }
    reverse(path.begin(), path.end());
    return path;
}

void calc(int source, int target, const Graph &graph) {
    const int n = static_cast<int>(graph.size());
    if (source < 0 || source >= n || target < 0 || target >= n) {
        cerr << "Vertex out of range: graph has " << n << " vertices (0.." << n - 1 << ")\n";
        return;
    }

    vector<int> prev;
    vector<int> distances = dijkstra(graph, source, prev);

    if (distances[target] == INT_MAX) {
        cout << "\nNo path from " << source << " to " << target << ".\n";
        return;
    }

    // 注意：要传 prev，不是 distances——原始版本在这里传错了数组，路径永远打印不出来
    vector<int> shortest_path = get_shortest_path(prev, target);

    cout << "\nShortest distance from " << source << " to " << target << ": "
         << distances[target] << endl;
    cout << "Shortest path: ";
    for (size_t i = 0; i < shortest_path.size(); ++i) {
        cout << shortest_path[i];
        if (i + 1 != shortest_path.size()) cout << " -> ";
    }
    cout << endl;
}

int main() {
    // 12 个上海景点之间的权重图（无向，边权即距离/时间）
    Graph graph = {
        {{1, 67}, {3, 27}},
        {{0, 67}},
        {{3, 19}},
        {{11, 57}, {9, 71}, {5, 68}, {2, 19}, {0, 27}},
        {{7, 37}, {5, 68}},
        {{8, 96}, {6, 43}, {4, 67}, {3, 68}},
        {{5, 43}},
        {{4, 37}},
        {{5, 96}},
        {{10, 88}, {3, 71}},
        {{9, 88}},
        {{3, 57}},
    };

    int source = 0, target = 0;
    cout << "Vertices: 0.." << graph.size() - 1 << endl;
    cout << "Source = ";
    if (!(cin >> source)) return 0;
    cout << "Target = ";
    if (!(cin >> target)) return 0;

    calc(source, target, graph);
    return 0;
}
