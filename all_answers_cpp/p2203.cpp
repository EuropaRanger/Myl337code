#include <vector>
#include <algorithm>
#include <utility> 
#include<queue>
using namespace std;

class Solution {
private:
    void dijkstra(int src, vector<vector<pair<int, int>>>& graph, vector<long long>& dist) {
        priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> pq;
        dist[src] = 0;
        pq.push({0, src});
        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();
            if (d > dist[u]) continue;
            for (int i = 0; i < graph[u].size(); i++) {
                auto [v, w] = graph[u][i];
                if (dist[v] > d + w) {
                    dist[v] = d + w;
                    pq.push({dist[v], v});
                }
            }
        }
    }
public:
    long long minimumWeight(int n, vector<vector<int>>& edges, int src1, int src2, int dest) {
        vector<long long> dist1(n, 1e18), dist2(n, 1e18), dist3(n, 1e18);
        vector<vector<pair<int, int>>> graph(n), reverseGraph(n);
        for (auto& edge : edges) {
            int u = edge[0], v = edge[1], w = edge[2];
            graph[u].push_back({v, w});
            reverseGraph[v].push_back({u, w});
        }
        dijkstra(src1, graph, dist1);
        dijkstra(src2, graph, dist2);
        dijkstra(dest, reverseGraph, dist3);
        long long minWeight = 1e18;
        for (int i = 0; i < n; i++) {
            if (dist1[i] < 1e18 && dist2[i] < 1e18 && dist3[i] < 1e18) {
                minWeight = min(minWeight, dist1[i] + dist2[i] + dist3[i]);
            }
        }
        return minWeight == 1e18 ? -1 : minWeight;
    }
};