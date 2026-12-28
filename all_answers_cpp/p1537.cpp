#include <vector>
using namespace std;

class Solution {
public:
    int maxSum(vector<int>& nums1, vector<int>& nums2) {
        int n = nums1.size();
        int m = nums2.size();
        int i = 0, j = 0;
        int mod = 1e9+7;
        long long sum1 = 0, sum2 = 0;
        while(i<n||j<m){
            if(i<n && (j>=m || nums1[i] < nums2[j])){
                sum1 += nums1[i++];
            } else if(j<m && (i>=n || nums1[i] > nums2[j])){
                sum2 += nums2[j++];
            } else {
                if(nums1[i] == nums2[j]){
                    long long temp = max(sum1, sum2) + nums1[i];
                    sum1 = temp;
                    sum2 = temp;
                    i++;
                    j++;
                }
            }   
        }
        return max(sum1, sum2) % mod;
    }
};