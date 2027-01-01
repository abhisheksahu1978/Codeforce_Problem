#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    long long l1, r1, l2, r2;
    if (!(cin >> l1 >> r1 >> l2 >> r2)) return 0;

    long long L = max(l1, l2);
    long long R = min(r1, r2);

    if (L <= R) {
        cout << L << " " << R << "\n";
    } else {
        cout << -1 << "\n";
    }

    return 0;
}