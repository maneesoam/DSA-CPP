class Solution {
public:
    long long maxProduct(vector<int>& nums) {

        long long first = 0;
        long long second = 0;

        for(int i = 0; i < nums.size(); i++) {

            long long val = abs(nums[i]);

            if(val >= first) {
                second = first;
                first = val;
            }
            else if(val > second) {
                second = val;
            }
        }

        return first * second * 100000;
    }
};