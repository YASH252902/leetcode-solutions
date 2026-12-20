#include <vector>
#include <stack>
using namespace std;

class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        int n = nums.size();
        long long ans = 0;
        stack<int> st;

        // 1. Subtract sum of subarray minimums
        for (int i = 0; i <= n; ++i) {
            while (!st.empty() && (i == n || nums[st.top()] >= nums[i])) {
                int mid = st.top();
                st.pop();
                int left = st.empty() ? -1 : st.top();
                int right = i;
                ans -= (long long)nums[mid] * (mid - left) * (right - mid);
            }
            st.push(i);
        }

        // Clear stack for the second pass
        while (!st.empty()) st.pop();

        // 2. Add sum of subarray maximums
        for (int i = 0; i <= n; ++i) {
            while (!st.empty() && (i == n || nums[st.top()] <= nums[i])) {
                int mid = st.top();
                st.pop();
                int left = st.empty() ? -1 : st.top();
                int right = i;
                ans += (long long)nums[mid] * (mid - left) * (right - mid);
            }
            st.push(i);
        }

        return ans;
    }
};