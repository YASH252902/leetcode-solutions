#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();
        if (n <= 2) return n;

        vector<int> left(n, 1);
        vector<int> right(n, 1);

        // Longest non-decreasing subarray ending at i
        for (int i = 1; i < n; ++i) {
            if (nums[i] >= nums[i - 1]) {
                left[i] = left[i - 1] + 1;
            }
        }

        // Longest non-decreasing subarray starting at i
        for (int i = n - 2; i >= 0; --i) {
            if (nums[i] <= nums[i + 1]) {
                right[i] = right[i + 1] + 1;
            }
        }

        // Baseline: replacing index 0 or index n - 1
        int ans = max(right[1] + 1, left[n - 2] + 1);

        for (int i = 1; i < n - 1; ++i) {
            // Option 1: Extend left or right subarray by replacing nums[i]
            ans = max({ans, left[i - 1] + 1, right[i + 1] + 1});
            
            // Option 2: Bridge both sides if neighbors are non-decreasing
            if (nums[i - 1] <= nums[i + 1]) {
                ans = max(ans, left[i - 1] + 1 + right[i + 1]);
            }
        }

        return ans;
    }
};
