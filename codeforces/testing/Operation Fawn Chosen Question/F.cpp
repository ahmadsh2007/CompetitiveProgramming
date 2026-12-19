#include <bits/stdc++.h>
using namespace std;
int main() {
    int t = 1;
    cin >> t;
    while (t--) {
        int n; cin >> n;
        vector<int> a(n);
        for (auto &x : a) cin >> x;

        map<int, int> freq;
        for (const int& x : a) {
            freq[x]++;
        }

        bool ultimateMoverBySealTheGoatDefeatingMyGoatMrMoon = false;
        for (const auto&[key, cnt] : freq) {
            if (cnt > 1) {
                ultimateMoverBySealTheGoatDefeatingMyGoatMrMoon = true;
            }
        }

        if (n == 1) {
            cout << "Moon" << endl;
        }
        else if (ultimateMoverBySealTheGoatDefeatingMyGoatMrMoon) {
            cout << "Moon" << endl;
        }
        else {
            cout << (n % 2 ? "Moon" : "Seal") << endl;
        }
    }
    return 0;
}