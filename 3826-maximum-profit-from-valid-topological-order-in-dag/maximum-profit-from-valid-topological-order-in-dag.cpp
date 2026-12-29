class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        // Fast path: with no dependencies, sort ascending so larger scores get larger positions
        if (edges.empty()) {
            sort(score.begin(), score.end());
            int total = 0;
            for (int i = 0; i < n; ++i) {
                total += score[i] * (i + 1);
            }
            return total;
        }

        // prereq[v] stores a bitmask of all nodes u that must appear before v
        vector<int> prereq(n, 0);
        for (const auto& e : edges) {
            prereq[e[1]] |= (1 << e[0]);
        }

        int totalMasks = 1 << n;
        // dp[mask] = max profit for placing the subset of nodes in `mask`
        // -1 marks invalid/unreachable topological prefixes
        vector<int> dp(totalMasks, -1);
        dp[0] = 0;

        for (int mask = 0; mask < totalMasks; ++mask) {
            if (dp[mask] == -1) continue;

            // The next node placed gets 1-based position (number of placed nodes + 1)
            int pos = __builtin_popcount(mask) + 1;

            for (int i = 0; i < n; ++i) {
                if (mask & (1 << i)) continue; // Already placed

                // Valid to place node i iff all its prerequisites are already in `mask`
                if ((mask & prereq[i]) == prereq[i]) {
                    int nextMask = mask | (1 << i);
                    dp[nextMask] = max(dp[nextMask], dp[mask] + score[i] * pos);
                }
            }
        }

        return dp[totalMasks - 1];
    }
};