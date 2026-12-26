#include <vector>
#include <functional>
#include<unordered_map>
#include<queue>
using namespace std;

class Solution {
public:
    int subarraysDivByK(vector<int>& nums, int k) {
        int preSum = 0;
        unordered_map<int,int> mp;
        mp[0] = 1;
        int count = 0;
        for (int num : nums) {
            preSum += num;
            int mod = ((preSum % k) + k) % k;
            if (mp.find(mod) != mp.end()) {
                count += mp[mod];
            }
            mp[mod]++;
        }
        return count;
    }
};