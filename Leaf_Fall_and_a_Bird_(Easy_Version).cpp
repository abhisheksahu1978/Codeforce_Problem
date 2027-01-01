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
        vector<vector<int>> g(n + 1);
        for (int i = 0; i < n - 1; ++i) {
            int u, v;
            cin >> u >> v;
            g[u].push_back(v);
            g[v].push_back(u);
        }

        // root the tree at 1, iterative order
        vector<int> parent(n + 1, 0), order;
        order.reserve(n);
        order.push_back(1);
        parent[1] = -1;
        for (size_t i = 0; i < order.size(); ++i) {
            int x = order[i];
            for (int y : g[x]) if (y != parent[x]) {
                parent[y] = x;
                order.push_back(y);
            }
        }

        vector<char> cleanDown(n + 1, 0), cleanUp(n + 1, 0);
        // cleanDown[y] = clean[parent[y] -> y]
        // cleanUp[y]   = clean[y -> parent[y]]
        vector<int> badChildClean(n + 1, 0);
        vector<long long> survDown(n + 1, 0), survUp(n + 1, 0);
        vector<long long> sumChildSurv(n + 1, 0);

        // bottom-up
        for (int i = n - 1; i >= 0; --i) {
            int x = order[i];
            if (parent[x] > 0) {
                cleanDown[x] = (a[x] < a[parent[x]] && badChildClean[x] == 0);
                survDown[x] = cleanDown[x] ? 0 : 1 + sumChildSurv[x];
                if (!cleanDown[x]) ++badChildClean[parent[x]];
                sumChildSurv[parent[x]] += survDown[x];
            }
        }

        // top-down
        vector<long long> f(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            int x = order[i];
            long long totalSurv = sumChildSurv[x] + (parent[x] > 0 ? survUp[x] : 0);
            f[x] = 1 + totalSurv;
            int badOut = badChildClean[x] + (parent[x] > 0 && !cleanUp[x] ? 1 : 0);
            for (int y : g[x]) if (parent[y] == x) {
                int badExceptY = badOut - (cleanDown[y] ? 0 : 1);
                cleanUp[y] = (a[x] < a[y] && badExceptY == 0);
                survUp[y] = cleanUp[y] ? 0 : 1 + (totalSurv - survDown[y]);
            }
        }

        long long mn = *min_element(f.begin() + 1, f.end());
        long long ans = 0;
        for (int i = 1; i <= n; ++i) if (f[i] == mn) ++ans;
        cout << ans << '\n';
    }
    return 0;
}