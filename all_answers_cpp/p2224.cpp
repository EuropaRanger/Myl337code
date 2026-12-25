#include <string>
using namespace std;

class Solution {
public:
    int convertTime(string current, string correct) {
        int cur_h = stoi(current.substr(0, 2));
        int cur_m = stoi(current.substr(3, 2));
        int cor_h = stoi(correct.substr(0, 2));
        int cor_m = stoi(correct.substr(3, 2));
        int diff = (cor_h * 60 + cor_m) - (cur_h * 60 + cur_m);
        int res = 0;
        for (int x : {60, 15, 5, 1}) {
            res += diff / x;
            diff %= x;
        }
        return res;
    }
};