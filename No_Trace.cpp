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
        map<pair<int, long long>, long long> cnt;
        int eps = 1;          // +1 or -1
        long long v = 0;
        cnt[{eps, v}] = 1;    // empty prefix
        long long ans = 0;
        for (int i = 0; i < n; ++i) {
            char c;
            cin >> c;
            if (c == 'T') {
                long long x;
                cin >> x;
                v += 2 * x;
            } else {          // 'S'
                v = -v;
                eps = -eps;
            }
            ans += cnt[{eps, v}];
            ++cnt[{eps, v}];
        }
        cout << ans << '\n';
    }
    return 0;
}