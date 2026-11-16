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
    int countRangeSum(vector<int>& nums, int lower, int upper) {
        using ll = long long;
        int n = nums.size();
        vector<ll> s(n+1);
        for(int i = 0;i<n;++i){
            s[i+1] = s[i]+nums[i];
        }
        vector<ll> arr((n+1)*3);
        for(int i = 0,j = 0;i<=n;++i,j+=3){
            arr[j] = s[i];
            arr[j+1] = s[i]-lower;
            arr[j+2] = s[i]-upper;
        }
        sort(arr.begin(),arr.end());
        arr.erase(unique(arr.begin(),arr.end()),arr.end());
        int m = arr.size();
        BIT tree(m);
        int ans = 0;
        for(int i = 0;i<=n;++i){
            int l = lower_bound(arr.begin(),arr.end(),s[i]-upper)-arr.begin()+1;
            int r = lower_bound(arr.begin(),arr.end(),s[i]-lower)-arr.begin()+1;
            ans+=tree.query(r)-tree.query(l-1);
            tree.update(lower_bound(arr.begin(),arr.end(),s[i])-arr.begin()+1,1);
        }
        return ans;
    }
};