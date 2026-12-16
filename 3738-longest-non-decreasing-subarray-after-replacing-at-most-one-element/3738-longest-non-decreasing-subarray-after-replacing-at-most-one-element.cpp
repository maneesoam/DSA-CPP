class Solution {
public:
    int longestSubarray(vector<int>& nums) {

        int n = nums.size();

        vector<int> L(n, 1);
        vector<int> R(n, 1);

        // Calculate Left array
        for(int i = 1; i < n; i++) {

            if(nums[i] >= nums[i-1]) {
                L[i] = L[i-1] + 1;
            }
        }

        // Calculate Right array
        for(int i = n-2; i >= 0; i--) {

            if(nums[i] <= nums[i+1]) {
                R[i] = R[i+1] + 1;
            }
        }

        int ans = 1;

        // Without replacement
        for(int i = 0; i < n; i++) {
            ans = max(ans, L[i]);
        }

        // Try replacing every index
        for(int i = 0; i < n; i++) {

            int left = (i > 0) ? L[i-1] : 0;
            int right = (i < n-1) ? R[i+1] : 0;

            // Replace current element and extend left or right
            ans = max(ans, max(left, right) + 1);

            // Can we connect both sides?
            if(i > 0 && i < n-1 &&
               nums[i-1] <= nums[i+1]) {

                ans = max(ans, left + 1 + right);
            }
        }

        return ans;
    }
};