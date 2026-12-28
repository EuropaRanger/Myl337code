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
    int getMaxLen(vector<int>& nums) {
        int n = nums.size();
        int negLen = 0,posLen = 0;
        int maxLen = 0;
        for(int i=0;i<n;i++){
            if(nums[i]>0){
                posLen++;
                negLen = (negLen>0)?negLen+1:0;
            } else if(nums[i]<0){
                int temp = posLen;
                posLen = (negLen>0)?negLen+1:0;
                negLen = temp+1;
            } else {
                posLen = 0;
                negLen = 0;
            }
            maxLen = max(maxLen,posLen);
        }
        return maxLen;
    }
};