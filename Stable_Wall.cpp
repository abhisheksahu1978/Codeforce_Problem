#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int t;
cin >> t;

while (t--) {
    int n, m;
    cin >> n >> m;

    vector<string> s(n);

    for (int i = 0; i < n; i++)
        cin >> s[i];

    sort(s.begin(), s.end(), [](const string& a, const string& b) {
        return count(a.begin(), a.end(), '#') < count(b.begin(), b.end(), '#');
    });

    bool ok = true;

    for (int i = 0; i + 1 < n; i++) {
        for (int j = 0; j < m; j++) {
            if (s[i][j] == '#' && s[i + 1][j] == '.') {
                ok = false;
            }
        }
    }

    cout << (ok ? "YES\n" : "NO\n");
}

return 0;
}