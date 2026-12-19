#include <bits/stdc++.h>
using namespace std;
int main() {
    int t = 1;
    cin >> t;
    while (t--) {
        int n; cin >> n;
        vector<int> a(n);
        for (auto &x : a) cin >> x;

        bool odd = false;
        for (const int& x: a) {
            if (x % 2) {
                odd = true;
                break;
            }
        }

        if (!odd) {
            cout << "-1" << endl;
            continue;
        }

        int cur = 0;
        int ans = 0;
        for (const int& x : a) {
            cur ^= x;
            if (cur % 2) {
                cur = 0;
                ans++;
            }
        }

        cout << ans << endl;
    }
    return 0;
}