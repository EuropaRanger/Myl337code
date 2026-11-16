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
    vector<int> countSmaller(vector<int>& nums) {
        int m = nums.size();
        int max = *max_element(nums.begin(),nums.end());
        int min = *min_element(nums.begin(),nums.end());
        BIT tree(max-min+1);
        vector<int> ans(m);
        for(int i = m-1;i>=0;--i){
            ans[i] = tree.query(nums[i]-min);
            tree.update(nums[i]-min+1,1);
        }
        return ans;
    }
};