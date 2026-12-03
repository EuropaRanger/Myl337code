#include <vector>
using namespace std;

class Solution {
public:
    int surfaceArea(vector<vector<int>>& grid) {
        int n = grid.size();
        vector<int> dir = {1,0,-1,0,1};
        int res = 0;
        for(int i = 0;i<n;++i){
            for(int j = 0;j<n;++j){
                if(grid[i][j]==0)continue;
                int cur = 2+4*grid[i][j];
                for(int k = 0;k<4;++k){
                    int x = i+dir[k],y = j+dir[k+1];
                    if(0<=x&&x<n&&0<=y&&y<n){
                        cur-=min(grid[x][y],grid[i][j]);
                    }
                }
                res+=cur;
            }
        }
        return res;
    }
};