#include <vector>
#include<unordered_map>
using namespace std;

class Solution {
public:
    int findMaxLength(vector<int>& nums) {
        int n = nums.size();
        int preSum = 0;
        int length = 0;
        unordered_map<int,int> mp;
        mp[0] = -1;
        for (int i = 0; i < n; i++) {
            preSum += nums[i] == 0 ? -1 : 1;
            if (mp.find(preSum) != mp.end()) {
                length = max(length, i - mp[preSum]);
            } else {
                mp[preSum] = i;
            }
        }
        return length;
    }
};