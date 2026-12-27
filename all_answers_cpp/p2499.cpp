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
    long long minimumTotalCost(vector<int>& nums1, vector<int>& nums2) {
        int n = nums1.size();
        long long ans = 0;
        int same = 0;
        unordered_map<int, int> cnt;
        
        // 收集冲突位置
        for (int i = 0; i < n; ++i) {
            if (nums1[i] == nums2[i]) {
                ans += i;
                ++same;
                ++cnt[nums1[i]];
            }
        }
        
        // 找最高频值
        int maxFreq = 0, lead = -1;
        for (auto& [val, freq] : cnt) {
            if (freq > maxFreq) {
                maxFreq = freq;
                lead = val;
            }
        }
        
        // 贪心引入外部位置
        for (int i = 0; i < n && maxFreq * 2 > same; ++i) {
            if (nums1[i] != nums2[i] && nums1[i] != lead && nums2[i] != lead) {
                ans += i;
                ++same;
            }
        }
        
        return maxFreq * 2 > same ? -1 : ans;
    }
};