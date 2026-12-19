#include <bits/stdc++.h>
using namespace std;
int main() {
    int t = 1;
    cin >> t;
    while (t--) {
        int n; cin >> n;
        vector<int> x(n);
        for (auto &it : x) cin >> it;

        sort(x.begin(), x.end());
        int ans = 10;
        for (int i = 1; i < n; ++i) {
            ans += min(10, x[i] - x[i - 1]);
        }

        cout << ans << endl;
    }
    return 0;
}