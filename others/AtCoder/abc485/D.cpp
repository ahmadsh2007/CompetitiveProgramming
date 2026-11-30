/*
       بسم الله الرحمن الرحيم
    أسالك يا الله التوفيق والنجاح
*/
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define str string

template<class T>istream& operator>>(istream& in, vector<T>& v){for(auto& x:v) in>>x;return in;}
template<class T>ostream& operator<<(ostream& out, vector<T>& v){for(auto& x:v) out<<x<<' ';return out;}

static const int IO_SPEEDUP = [](){
    ios::sync_with_stdio(false);
    cout.tie(nullptr);
    cin.tie(nullptr);
    return 0;
}();

void solve() {
    int n; cin >> n;
    str s; cin >> s;

    vector<vector<int>> nxt(3, vector<int>(n + 1, n));
    for (int i = n - 1; i >= 0; --i) {
        for (int c = 0; c < 3; ++c) nxt[c][i] = nxt[c][i + 1];
        nxt[s[i] - 'A'][i] = i;
    }

    vector<int> last(3, -1);
    for (int i = 0; i < n; ++i) last[s[i] - 'A'] = i;

    int l = 0, r = n;
    for (int i = 0; i < 3; ++i) {
        l = max(l, nxt[i][0] + 1);
        r = min(r, last[i]);
    }

    int ans = 0;
    for (int i = l; i < n; ++i) {
        int cur = 0;
        for (int j = 0; j < 3; ++j) {
            cur = max(cur, nxt[j][i]);
        }

        ans += max(0ll, r - cur);
    }

    cout << ans << endl;
}

const int TESTCASES = 0;
signed main() {
    // print("Leeking"); // Yes, it works and yes, it's Python

    int TTT = 1;
    if (TESTCASES) cin >> TTT;
    while (TTT--) solve();
    return 0;
}