class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();

        vector<int> diff(n - 1);

        for (int i = 0; i < n - 1; i++) {
            diff[i] = nums[i + 1] - nums[i];
        }

        int m = n - 1;

        vector<int> left(m, 1);
        vector<int> right(m, 1);

        // Consecutive equal differences from left
        for (int i = 1; i < m; i++) {
            if (diff[i] == diff[i - 1]) {
                left[i] = left[i - 1] + 1;
            }
        }

        // Consecutive equal differences from right
        for (int i = m - 2; i >= 0; i--) {
            if (diff[i] == diff[i + 1]) {
                right[i] = right[i + 1] + 1;
            }
        }

        int ans = 2;

        // Replace an endpoint of an existing arithmetic subarray
        for (int i = 0; i < m; i++) {
            ans = max(ans, min(n, left[i] + 2));
        }

        // Replace an internal element
        for (int i = 1; i < n - 1; i++) {

            int sum = diff[i - 1] + diff[i];

            if (sum % 2 != 0)
                continue;

            int d = sum / 2;

            int l = 0, r = 0;

            if (i - 2 >= 0 && diff[i - 2] == d) {
                l = left[i - 2];
            }

            if (i + 1 < m && diff[i + 1] == d) {
                r = right[i + 1];
            }

            ans = max(ans, l + r + 3);
        }

        return min(ans, n);
    }
};