class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {

        unordered_map<char, unordered_set<char>> mp;

        // Step 1: Store all replacement mappings
        for (auto &m : mappings) {
            mp[m[0]].insert(m[1]);
        }

        int n = s.length();
        int m = sub.length();

        // Step 2: Check every possible starting position
        for (int i = 0; i <= n - m; i++) {

            bool match = true;

            // Step 3: Compare characters
            for (int j = 0; j < m; j++) {

                if (s[i + j] == sub[j]) {
                    continue;
                }

                else if (mp[sub[j]].find(s[i + j]) != mp[sub[j]].end()) {
                    continue;
                }

                else {
                    match = false;
                    break;
                }
            }

            // Step 4: If all characters match
            if (match) {
                return true;
            }
        }

        return false;
    }
};