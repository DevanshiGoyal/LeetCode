class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget, int minPrice = 1E9) {
        int n = items.size();
        vector<int> freq(n + 1);
        for (int i = 0; i < n; i++) {
            freq[items[i][0]]++;
            minPrice = min(minPrice, items[i][1]);
        }
        
        vector<int> cnt(n + 1);
        for (int i = 1; i <= n; i++) {
            for (int j = i; j <= n; j += i) {
                cnt[i] += freq[j];
            }
        }

        vector<pair<int, int>> ord(n);
        for (int i = 0; i < n; i++) {
            ord[i] = {cnt[items[i][0]], items[i][1]};
        }
        
        sort(ord.begin(), ord.end(), [&](auto& x, auto& y) {
            return min(2, x.first) * y.second > min(2, y.first) * x.second;
        });

        int ans = 0;
        for (int i = 0; i < n; i++) {
            auto [freq, price] = ord[i];
            if (min(2, freq) * minPrice <= price) {
                break;
            }
            freq--;
            if (price <= budget) {
                int x = min(freq, budget / price);
                ans += 2 * x;
                budget -= x * price;
            }
        }
        ans += budget / minPrice;
        return ans;
    }
};