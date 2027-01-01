#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<long long> a(n);
        for (int i = 0; i < n; i++) cin >> a[i];
        
        bool ok = true;
        for (int i = 0; i + 1 < n; i++) {
            if (abs(a[i] - a[i + 1]) > 1) ok = false;
        }
        
        if (!ok) {
            cout << -1 << '\n';
            continue;
        }
        
        int ans = 0;
        for (int i = 0; i < n; i++) {
            bool leftOk = (i == 0 || a[i] <= a[i - 1]);
            bool rightOk = (i == n - 1 || a[i] <= a[i + 1]);
            if (leftOk && rightOk) ans++; // ye valley hai
        }
        cout << ans << '\n';
    }
    return 0;
}