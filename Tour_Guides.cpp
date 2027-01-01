#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int n;
        cin >> n;
        vector<long long> a(n + 1);
        for (int i = 1; i <= n; ++i) cin >> a[i];

        // expire[r] = values a_i of guides whose last valid r is < r,
        // i.e. they must be removed before processing r
        vector<vector<long long>> expire(n + 2);
        for (int i = 1; i <= n; ++i) {
            long long last = (long long)i + a[i] - 1; // last r for guide i
            if (last < n) expire[last + 1].push_back(a[i]);
        }

        multiset<long long> active;
        vector<int> dp(n + 1, 0);
        for (int r = 1; r <= n; ++r) {
            for (long long v : expire[r]) {
                auto it = active.find(v);
                if (it != active.end()) active.erase(it);
            }
            active.insert(a[r]);

            dp[r] = dp[r - 1];
            if (!active.empty()) {
                long long len = *active.begin(); // smallest feasible length
                if (len <= r) {
                    dp[r] = max(dp[r], dp[r - (int)len] + 1);
                }
            }
        }
        cout << dp[n] << '\n';
    }
    return 0;
}