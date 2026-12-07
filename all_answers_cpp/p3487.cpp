#include <vector>
#include <algorithm>
using namespace std;

class Solution {
public:
    int maxSum(vector<int>& nums) {
        int n = nums.size();
        vector<int> cnt(101);
        int sum = nums[0];
        if(nums[0]>=0)++cnt[nums[0]];
        for(int i = 1;i<n;++i){
            if(sum<0){
                sum = max(sum,nums[i]);
                if(nums[i]>=0)++cnt[nums[i]];
                continue;
            }
            if(nums[i]>=0&&cnt[nums[i]]==0){
                ++cnt[nums[i]];
                sum+=nums[i];
            }
        }
        return sum;
    }
};