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
    vector<int> c;
    int n;
    public:
    BIT(int x):n(x),c(x+1){};
    void update(int x,int delta){
        while(x<=n){
            c[x]+=delta;
            x+=x&-x;
        }
    }
    long long query(int x){
        long long s = 0;
        while(x){
            s+=c[x];
            x-=x&-x;
        }
        return s;
    }
};
class Solution {
public:
    long long goodTriplets(vector<int>& nums1, vector<int>& nums2) {
        int n = nums1.size();
        vector<int> n2i(n);
        for(int i = 0;i<n;++i){
            n2i[nums2[i]] = i+1;
        }
        BIT tree(n);
        long long ans = 0;
        for(int i = 0;i<n;++i){
            int cur = n2i[nums1[i]];
            ans += 1ll*tree.query(cur)*(n-cur-(i - tree.query(cur)));
            tree.update(cur,1);
        }
        return ans;
    }
};