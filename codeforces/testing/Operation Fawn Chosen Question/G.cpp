#include <bits/stdc++.h>
using namespace std;
int main() {
    int t = 1;
    cin >> t;
    while (t--) {
        int n; cin >> n;
        string s; cin >> s;
        
        map<int, int> freq;
        freq[0] = 1;
        long long ans = 0;
        int cur = 0;
        for (int i = 0; i < n; ++i) {
            if (s[i] == 'B') {
                freq.clear();
                freq[0] = 1;
                cur = 0;
                continue;
            }

            if (s[i] == 'R') cur++;
            if (s[i] == 'G') cur--;

            ans += freq[cur];
            freq[cur]++;
        }

        cout << ans << endl;
    }
    return 0;
}