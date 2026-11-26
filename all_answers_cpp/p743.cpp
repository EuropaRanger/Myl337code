#include <vector>
#include <string>
#include <functional>
#include <algorithm>
#include <utility> 
#include<unordered_set>
#include<numeric>
#include<stack>
#include<queue>
#include<map>
using namespace std;

class Solution {
public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        using PII = pair<int, int>;
        vector<vector<int>> graph(n + 1,vector<int>(n + 1, -1));
        for (auto& time : times) {
            graph[time[0]][time[1]] = time[2];
        }
        priority_queue<PII, vector<PII>, greater<PII>> pq;
        vector<int> dist(n + 1, INT_MAX);
        dist[k] = 0;
        pq.push({0, k});
        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();
            if (d > dist[u]) continue;
            for (int v = 1; v <= n; ++v) {
                if (graph[u][v] != -1) {
                    int newDist = d + graph[u][v];
                    if (newDist < dist[v]) {
                        dist[v] = newDist;
                        pq.push({newDist, v});
                    }
                }
            }
        }
        int minDist = -1;
        for (int i = 1; i <= n; ++i) {
            minDist = max(minDist, dist[i]);
        }
        return minDist == INT_MAX ? -1 : minDist;
    }
};