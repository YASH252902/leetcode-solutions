#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        bool canReplace[128][128] = {};
        for (const auto& m : mappings) {
            canReplace[m[0]][m[1]] = true;
        }

        int n = s.size();
        int m = sub.size();

        for (int i = 0; i <= n - m; ++i) {
            bool match = true;
            for (int j = 0; j < m; ++j) {
                char orig = sub[j];
                char target = s[i + j];
                if (orig != target && !canReplace[orig][target]) {
                    match = false;
                    break;
                }
            }
            if (match) return true;
        }

        return false;
    }
};