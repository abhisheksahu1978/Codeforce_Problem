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
        map<long long, long long> cnt; // pad -> frogs there
        for (int i = 0; i < n; ++i) {
            long long a;
            cin >> a;
            ++cnt[a];
        }
        long long ans = 0;
        while (!cnt.empty()) {
            auto it = cnt.begin();          // smallest pad
            long long x = it->first;
            long long c = it->second;
            cnt.erase(it);
            if (c <= 1) continue;           // frog stays
            long long excess = c - 1;       // must jump up
            ans += excess;
            long long p = x & -x;           // lowbit
            cnt[x + p] += excess;
        }
        cout << ans << '\n';
    }
    return 0;
}