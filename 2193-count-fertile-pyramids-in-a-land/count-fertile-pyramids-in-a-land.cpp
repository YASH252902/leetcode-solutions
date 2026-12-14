#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {
        int ans = count(grid);
        reverse(grid.begin(), grid.end());
        ans += count(grid);
        return ans;
    }

private:
    int count(vector<vector<int>> dp) {
        int m = dp.size();
        int n = dp[0].size();
        int ans = 0;

        // Iterate bottom-up from the second-to-last row
        for (int i = m - 2; i >= 0; --i) {
            for (int j = 1; j < n - 1; ++j) {
                if (dp[i][j] == 1) {
                    // Maximum pyramid height with apex at (i, j)
                    dp[i][j] = min({dp[i + 1][j - 1], dp[i + 1][j], dp[i + 1][j + 1]}) + 1;
                    // Subtract 1 because a single cell (height 1) is not a valid pyramid
                    ans += dp[i][j] - 1;
                }
            }
        }
        return ans;
    }
};
