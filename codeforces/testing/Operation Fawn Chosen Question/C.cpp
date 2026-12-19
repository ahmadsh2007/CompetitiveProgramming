#include <bits/stdc++.h>
using namespace std;
int main() {
    int t = 1;
    cin >> t;
    while (t--) {
        int n; cin >> n;
        vector<int> a(n);
        for (auto &x : a) cin >> x;

        if (is_sorted(a.begin(), a.end())) {
            cout << "YES" << endl;
            continue;
        }

        bool p[2] = {false, false};
        for (const int& x : a) {
            p[x % 2] = true;
        }
        if (p[0] and p[1]) {
            cout << "YES" << endl;
        }
        else {
            cout << "NO" << endl;
        }
    }
    return 0;
}