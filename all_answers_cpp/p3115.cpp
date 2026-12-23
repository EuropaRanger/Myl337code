#include <vector>
#include <functional>
#include<queue>
using namespace std;

class Solution {
public:
    int maximumPrimeDifference(vector<int>& nums) {
        int n = nums.size();
        vector<int> primes = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,73,79,83,89,97};
        vector<int> is_prime(101, 0);
        for (int p : primes) {
            is_prime[p] = 1;
        }
        int from = -1, to = -1;
        for (int i = 0; i < n; ++i) {
            if(is_prime[nums[i]]) {
                from = i;
                break;
            }
        }
        for (int i = n - 1; i >= 0; --i) {
            if(is_prime[nums[i]]) {
                to = i;
                break;
            }
        }
        return to - from;
    }
};