#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int n, k;
        cin >> n >> k;
        vector<int> a(n), b(n);
        for (int &x : a) cin >> x;
        for (int &x : b) cin >> x;

        int M = 1 << k;
        vector<int> cnt(M, 0);
        for (int i = 0; i < n; ++i) {
            cnt[a[i]] += 1;
            cnt[b[i]] += 1;
            cnt[a[i] | b[i]] -= 1;
        }
        // SOS DP: cnt[S] = sum_{x subset of S} F[x]
        for (int bit = 0; bit < k; ++bit) {
            for (int mask = 0; mask < M; ++mask) {
                if (mask & (1 << bit)) {
                    cnt[mask] += cnt[mask ^ (1 << bit)];
                }
            }
        }

        const long long INF = (long long)4e18;
        vector<long long> dp(M, INF);
        dp[0] = 0;
        for (int mask = 1; mask < M; ++mask) {
            int pc = __builtin_popcount((unsigned)mask);
            long long best = INF;
            for (int bit = 0; bit < k; ++bit) {
                if (mask & (1 << bit)) {
                    int prev = mask ^ (1 << bit);
                    long long cand = dp[prev] +
                        (long long)pc * (cnt[mask] - cnt[prev]);
                    best = min(best, cand);
                }
            }
            dp[mask] = best;
        }
        cout << dp[M - 1] << '\n';
    }
    return 0;
}