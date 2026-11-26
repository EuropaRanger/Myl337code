#include <vector>
#include <string>
#include <algorithm>
using namespace std;

class Solution {
private:
    class SegmentTree {
        private:
            int n;
            vector<int> pre, suf, best;
            string s;
        public:
            SegmentTree(string& s) {
                this->s = s;
                n = s.size();
                pre = vector<int>(n<<2);
                suf = vector<int>(n<<2);
                best = vector<int>(n<<2);
                build(0, n - 1, 0);
            }

            void build(int l, int r, int idx) {
                if (l == r) {
                    pre[idx] = suf[idx] = best[idx] = 1;
                    return;
                }
                int mid = (l + r) >> 1;
                build(l, mid, idx * 2 + 1);
                build(mid + 1, r, idx * 2 + 2);
                pushup(idx, l, r);
            }

            void pushup(int idx, int l, int r) {
                int mid = (l + r) >> 1;
                pre[idx] = pre[idx * 2 + 1];
                suf[idx] = suf[idx * 2 + 2];
                best[idx] = max(best[idx * 2 + 1], best[idx * 2 + 2]);
                if (s[mid] == s[mid + 1]) {
                    best[idx] = max(best[idx], suf[idx * 2 + 1] + pre[idx * 2 + 2]);
                    if (pre[idx * 2 + 1] == mid - l + 1) {
                        pre[idx] += pre[idx * 2 + 2];
                    }
                    if (suf[idx * 2 + 2] == r - mid) {
                        suf[idx] += suf[idx * 2 + 1];
                    }
                }
            }

            void update(int pos, char c, int l, int r, int idx) {
                if (l == r) {
                    s[pos] = c;
                    return;
                }
                int mid = (l + r) >> 1;
                if (pos <= mid) update(pos, c, l, mid, idx * 2 + 1);
                else update(pos, c, mid + 1, r, idx * 2 + 2);
                pushup(idx, l, r);
            }

            int query() {
                return best[0];
            }
    };
public:
    vector<int> longestRepeating(string s, string queryCharacters, vector<int>& queryIndices) {
        SegmentTree segTree(s);
        vector<int> res;
        for (int i = 0; i < queryCharacters.size(); ++i) {
            segTree.update(queryIndices[i], queryCharacters[i], 0, s.size() - 1, 0);
            res.push_back(segTree.query());
        }
        return res;
    }
};