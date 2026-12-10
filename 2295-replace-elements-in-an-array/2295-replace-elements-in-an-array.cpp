class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        
        unordered_map<int, int> mp;

        // Store number and its index
        for(int i = 0; i < nums.size(); i++) {
            mp[nums[i]] = i;
        }

        // Perform operations
        for(int i = 0; i < operations.size(); i++) {
            int oldVal = operations[i][0];
            int newVal = operations[i][1];

            int index = mp[oldVal];

            nums[index] = newVal;

            mp[newVal] = index;
            mp.erase(oldVal);
        }

        return nums;
    }
};