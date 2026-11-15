#include <vector>
#include <string>
#include <functional>
#include <algorithm>
#include <utility> 
#include<unordered_set>
#include<numeric>
#include<stack>
#include<queue>
using namespace std;

class BIT{
    private:
    vector<int> p;
    int n;

    public:
    BIT(int x):n(x),p(x+1){}
    void update(int x,int delta){
        while(x<=n){
            p[x]+=delta;
            x+=x&-x;
        }
    }
    int query(int x){
        int s = 0;
        while(x){
            s+=p[x];
            x-=x&-x;
        }
        return s;
    }
};

class Solution {
public:
    int createSortedArray(vector<int>& instructions) {
        const int mod = 1e9+7;
        int max = *max_element(instructions.begin(),instructions.end());
        BIT tree(max);
        int ans = 0;
        for(int i = 0;i<instructions.size();++i){
            int x = instructions[i];
            int cost = min(tree.query(x-1),i-tree.query(x));
            ans=(ans+cost)%mod;
            tree.update(x,1);
        }
        return ans;
    }
};