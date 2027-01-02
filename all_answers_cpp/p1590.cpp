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

class Solution {
public:
    int minSubarray(vector<int>& nums, int p) {
        int n = nums.size();
        vector<int> prefix(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            prefix[i + 1] = (prefix[i] + nums[i]) % p;
        }
        int target = prefix[n] % p;
        if(target == 0) return 0;
        unordered_map<int, int> mp;
        mp[0] = 0;
        int ans = n+1;
        for (int i = 1; i <= n; ++i) {
            int need = (prefix[i] - target + p) % p;
            if (mp.count(need)) {
                ans = min(ans, i - mp[need]);
            }
            mp[prefix[i]] = i;
        }
        return ans >= n ? -1 : ans;
    }
};