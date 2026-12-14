class Solution {
public:

    int countPyramids(vector<vector<int>>& grid) {

        int m = grid.size();
        int n = grid[0].size();

        auto count = [&](bool inverse) {

            vector<int> prev(n, 0);
            vector<int> curr(n, 0);

            int ans = 0;

            for(int k = 0; k < m; k++) {

                int i = inverse ? k : m - 1 - k;

                for(int j = 0; j < n; j++) {

                    if(grid[i][j] == 0) {
                        curr[j] = 0;
                    }

                    else {

                        int left = (j > 0) ? prev[j-1] : 0;

                        int middle = prev[j];

                        int right = (j < n-1) ? prev[j+1] : 0;

                        curr[j] = 1 + min({left, middle, right});

                        ans += curr[j] - 1;
                    }
                }

                swap(prev, curr);
            }

            return ans;
        };

        return count(false) + count(true);
    }
};
