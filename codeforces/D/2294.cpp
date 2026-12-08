/*
       بسم الله الرحمن الرحيم
    أسالك يا الله التوفيق والنجاح
*/
#include <bits/stdc++.h>
using namespace std;

template<class T>istream& operator>>(istream& in, vector<T>& v){for(auto& x:v) in>>x;return in;}
template<class T>ostream& operator<<(ostream& out, vector<T>& v){for(auto& x:v) out<<x<<' ';return out;}

#define endl '\n'
#define int long long
#define str string // What a Python
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()

static const int IO_SPEEDUP = [](){
    ios::sync_with_stdio(false);
    cout.tie(nullptr);
    cin.tie(nullptr);
    return 0;
}();

int dx[] = {-1, 1, 0, 0};
int dy[] = {0, 0, -1, 1};

const long long INF = 1e18;
const int MOD = 1e9 + 7;

void solve() {
    int n; cin >> n;
    vector<int> a(n);
    int u = 0;
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        u |= a[i];
    }

    vector<int> dp(128, INF);
    dp[0] = 0;
    for (const int& v : a) {
        for (int m = 0; m < 128; ++m) {
            dp[m | v] = min(dp[m | v], dp[m] + 1);
        }
    }

    int ans = 0;
    for (int bit = 0; bit < 7; ++bit) {
        int x = 0, cnt = 0;
        for (const int& v : a) {
            if ((v >> bit) & 1) {
                x |= v;
                cnt++;
            }
        }

        if (!cnt) continue;

        for (int m = 0; m < 128; ++m) {
            if (dp[m] != INF and !((m >> bit) & 1) and (((x | m) >> (bit + 1)) == (u >> (bit + 1)))) {
                ans = max(ans, n - cnt - dp[m]);
            }
        }
    }

    cout << ans << endl;
}

const int TESTCASES = 1;
signed main() {
    // print("Leeking"); // Yes, it works and yes, it's Python

    int TTT = 1;
    if (TESTCASES) cin >> TTT;
    while (TTT--) solve();
    return 0;
}