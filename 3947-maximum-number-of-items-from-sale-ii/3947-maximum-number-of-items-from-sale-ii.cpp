class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {

        int n = items.size();

        vector<int> freq(n + 1, 0);

        for (auto &it : items) {
            freq[it[0]]++;
        }

        vector<int> cnt(n + 1, 0);

        for (int i = 1; i <= n; i++) {
            for (int j = i; j <= n; j += i) {
                cnt[i] += freq[j];
            }
        }

        int minPrice = INT_MAX;

        for (auto &it : items) {
            minPrice = min(minPrice, it[1]);
        }

        vector<pair<int, int>> v;

        for (auto &it : items) {

            int factor = it[0];
            int price = it[1];

            int freeCount = cnt[factor] - 1;

            if (price <= 2LL * minPrice && freeCount > 0) {
                v.push_back({price, freeCount});
            }
        }

        sort(v.begin(), v.end());

        long long ans = 0;
        long long remaining = budget;

        for (auto &it : v) {

            long long price = it.first;
            long long count = it.second;

            long long canBuy = min(count, remaining / price);

            ans += 2 * canBuy;
            remaining -= canBuy * price;
        }

        ans += remaining / minPrice;

        return (int)ans;
    }
};