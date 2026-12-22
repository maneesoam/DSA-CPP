class Solution {
public:
    int minDeletion(string s, int k){
        int freq[26] = {0};

        // Step 1: Count frequency of each character
        for (char ch : s) {
            freq[ch - 'a']++;
        }

        // Step 2: Store non-zero frequencies
        vector<int> v;

        for (int i = 0; i < 26; i++) {
            if (freq[i] > 0) {
                v.push_back(freq[i]);
            }
        }

        // Step 3: Sort frequencies in ascending order
        sort(v.begin(), v.end());

        // Step 4: Delete characters with smallest frequencies
        int deletions = 0;
        int distinct = v.size();

        while (distinct > k) {
            deletions += v[0];
            v.erase(v.begin());
            distinct--;
        }

        return deletions;
    }
};