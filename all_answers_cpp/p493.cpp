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
    BIT(int x):n(x),c(x+1){}
    void update(int x,int delta){
        while(x<=n){
            c[x]+=delta;
            x+=x&-x;
        }
    }
    int query(int x){
        int s = 0;
        while(x){
            s+=c[x];
            x-=x&-x;
        }
        return s;
    }
};

class Solution {
public:
    int reversePairs(vector<int>& nums) {
        int n = nums.size();
        using ll = long long;
        vector<ll> arr;
        arr.reserve(2*n);
        for(int i = 0;i<n;++i){
            arr.push_back(nums[i]);
            arr.push_back(nums[i]*2LL);
        }
        sort(arr.begin(),arr.end());
        arr.erase(unique(arr.begin(),arr.end()),arr.end());
        int m = arr.size();
        BIT tree(m+1);
        int ans = 0;
        for(int i = 0;i<n;++i){
            int l = lower_bound(arr.begin(),arr.end(),2LL*nums[i])-arr.begin()+1;
            ans+=(i-tree.query(l));
            tree.update(lower_bound(arr.begin(),arr.end(),nums[i])-arr.begin()+1,1);
        }
        return ans;
    }
};