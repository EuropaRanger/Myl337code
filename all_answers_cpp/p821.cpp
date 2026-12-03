#include <vector>
#include <string>
#include<numeric>
using namespace std;

class Solution {
public:
    vector<int> shortestToChar(string s, char c) {
        int n = s.length();
        int last_c = -1;
        vector<int> res(n,INT_MAX);
        for(int i = 0;i<n;++i){
            if(s[i]==c){
                last_c = i;
            }
            if(last_c!=-1){
                res[i] = i-last_c;
            }
        }
        last_c = -1;
        for(int i = n-1;i>=0;--i){
            if(s[i]==c){
                last_c = i;
            }
            if(last_c!=-1&&last_c-i<res[i]){
                res[i] = last_c-i;
            }
        }
        return res;
    }
};