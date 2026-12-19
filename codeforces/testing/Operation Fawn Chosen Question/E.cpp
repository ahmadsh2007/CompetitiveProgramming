#include <bits/stdc++.h>
using namespace std;
int main() {
    int t = 1;
    cin >> t;
    while (t--) {
        int n, k; cin >> n >> k;
        vector<int> a(n);
        for (auto &x : a) cin >> x;

        vector<int> mex(n);
        int needed = 0;
        for (int i = 0; i < n; ++i) {
            if (a[i] == needed) {
                for (int j = i; j < i + k; ++j) {
                    mex[a[j]] = 1;
                }
                int idx = needed;
                while (idx < n and mex[idx]) idx++;
                needed = idx;
                i += k - 2;
            }
            
        }
    }
    return 0;
}