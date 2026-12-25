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
    int longestPalindromicSubsequence(string s, int k) {
        int n = s.size();
        vector<int> a(n);
        for (int i = 0; i < n; i++) a[i] = s[i] - 'a';

        // 贪心特判：整个串能否直接变成回文
        int total = 0;
        for (int i = 0; i < n / 2; i++) {
            int d = abs(a[i] - a[n - 1 - i]);
            total += min(d, 26 - d);
        }
        if (total <= k) return n;

        // dp[j][p]：当前 i 层下，区间 [i, j] 用至多 p 次操作的最长回文子序列
        // 用 pre 保存上一层的 dp 值（即 i+1 层）
        vector<vector<int>> dp(n, vector<int>(k + 1, 1));
        vector<vector<int>> pre(n, vector<int>(k + 1, 0));

        // i = n-1 时，区间 [n-1, n-1] 长度为 1，已初始化
        // 从 i = n-2 开始向下
        for (int i = n - 2; i >= 0; i--) {
            // 保存当前 dp 作为下一轮 i 的 pre
            pre = dp;

            // j = i 时，单字符区间
            for (int p = 0; p <= k; p++) dp[i][p] = 1;

            for (int j = i + 1; j < n; j++) {
                int d = abs(a[i] - a[j]);
                int cost = min(d, 26 - d);

                for (int p = 0; p <= k; p++) {
                    // 不配对：丢弃左端或右端
                    int res = max(pre[j][p], dp[j - 1][p]);

                    // 配对：花费 cost，两端贡献 +2
                    if (p >= cost) {
                        int inner = (i + 1 <= j - 1) ? pre[j - 1][p - cost] : 0;
                        res = max(res, inner + 2);
                    }
                    dp[j][p] = res;
                }
            }
        }
        return dp[n - 1][k];
    }
};