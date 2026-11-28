#include <vector>
#include <algorithm>
#include<numeric>
using namespace std;

class Uniset{
private:
    vector<int> p;
public:
    int n;
    Uniset(int x):p(x),n(x){
        iota(p.begin(),p.end(),0);
    }
    int find(int x){
        if(p[x]!=x)p[x] = find(p[x]);
        return p[x];
    }
    bool merge(int a,int b){
        int ra = find(a),rb = find(b);
        if(ra==rb)return false;
        p[ra] = rb;
        --n;
        return true;
    }
    void reset(){
        iota(p.begin(),p.end(),0);
        n = p.size();
    }
};

class Solution {
public:
    vector<vector<int>> findCriticalAndPseudoCriticalEdges(int n, vector<vector<int>>& edges) {
        for(int i = 0;i<edges.size();++i)edges[i].push_back(i);
        sort(edges.begin(),edges.end(),[](auto& a,auto& b){return a[2]<b[2];});
        auto Kruskal = [&edges](Uniset& graph,int& weight,int& exclude){
            for(auto& edge:edges){
                if(graph.n==1)break;
                if(edge[3]==exclude)continue;
                if(!graph.merge(edge[0],edge[1]))continue;
                weight+=edge[2];
            }
        };
        Uniset u(n);
        int v = 0;
        int nullindex = -1;
        Kruskal(u,v,nullindex);
        vector<int> crt;
        vector<int> non_crt;
        for(auto& edge:edges){
            u.reset();
            int ve = 0;
            Kruskal(u,ve,edge[3]);
            if(ve>v||u.n>1){
                crt.push_back(edge[3]);
                continue;
            }
            u.reset();
            ve = edge[2];
            u.merge(edge[0],edge[1]);
            Kruskal(u,ve,edge[3]);
            if(ve==v){
                non_crt.push_back(edge[3]);
            }
        }
        return {crt,non_crt};
    }
};