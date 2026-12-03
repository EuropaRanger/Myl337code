#include <vector>
#include <string>
#include <functional>
#include <algorithm>
#include <utility> 
#include<unordered_set>
#include<queue>
#include<numeric>
#include<stack>
#include<queue>
#include<map>
using namespace std;

class Solution {
public:
    int monkeyMove(int n) {
        long long res = 1,base = 2;
        long long mod = 1e9+7;
        while(n>0){
            if(n&1){
                res = res*base%mod;
            }
            base = base*base%mod;
            n>>=1;
        }
        return (res-2+mod)%mod;
    }
};