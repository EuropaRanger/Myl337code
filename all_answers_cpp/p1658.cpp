#include <vector>
#include <numeric>
using namespace std;

class Solution {
public:
    int minOperations(vector<int>& nums, int x) {
        int n = nums.size();
        int sum = accumulate(nums.begin(), nums.end(), 0);
        int target = sum - x;
        if (target < 0) return -1;
        if (target == 0) return n;
        int sum2 = 0, maxLen = -1, i = 0;
        for(int j = 0;j<n;++j){
            sum2 += nums[j];
            while(sum2>target){
                sum2-=nums[i++];
            }
            if(sum2==target) maxLen = max(maxLen, j-i+1);
        }
        return maxLen == -1 ? -1 : n - maxLen;
    }
};