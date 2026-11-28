#include <vector>
#include <string>
#include <functional>
#include <algorithm>
#include <utility> 
#include<unordered_set>
#include<queue>
#include<numeric>
#include<stack>
#include<queue>
#include<map>
using namespace std;

class Solution {
public:
    bool isBipartite(vector<vector<int>>& graph) {
        int n = graph.size();
        vector<char> color(n,0);
        queue<int> q;
        for(int i = 0;i<n;++i){
            if(color[i])continue;
            q.push(i);
            color[i] = 1;
            for(int step = 1;q.size();++step){
                int flag = step&1?2:1;
                for(int edge = q.size();edge;--edge){
                    int node = q.front();q.pop();
                    for(int neighbor:graph[node]){
                        if(color[neighbor]==0){
                            q.push(neighbor);
                            color[neighbor] = flag;
                        }else if(color[neighbor]==flag){
                            continue;
                        }else{
                            return false;
                        }
                    }
                }
            }
        }  
        return true;
    }
};