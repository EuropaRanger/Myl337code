#include <vector>
#include <functional>
#include<unordered_map>
#include<unordered_set>
#include<queue>
using namespace std;

class Solution {
public:
    int subarraySum(vector<int>& nums, int k) {
        int preSum = 0;
        unordered_map<int,int> mp;
        mp[0] = 1;
        int count = 0;
        for (int num : nums) {
            preSum += num;
            if (mp.find(preSum - k) != mp.end()) {
                count += mp[preSum - k];
            }
            mp[preSum]++;
        }
        return count;
    }
};