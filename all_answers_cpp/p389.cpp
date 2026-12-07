#include <vector>
#include <string>
using namespace std;

class Solution {
public:
    char findTheDifference(string s, string t) {
        vector<int> cnt(26);
        for(int i = 0;i<s.size();++i){
            ++cnt[s[i]-'a'];
        }
        for(int i = 0;i<t.size();++i){
            --cnt[t[i]-'a'];
        }
        for(int i = 0;i<26;++i){
            if(cnt[i])return 'a'+i;
        }
        return 0;
    }
};