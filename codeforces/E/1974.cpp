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
    int m, x; cin >> m >> x;

    vector<int> dp(50001, INF);
    dp[0] = 0;
    int tot = 0;
    for (int i = 1; i <= m; ++i) {
        int c, h; cin >> c >> h;
        tot += h;
        int have = (i - 1) * x;
        for (int j = tot; j >= h; --j) {
            if (dp[j - h] != INF and dp[j - h] + c <= have) {
                dp[j] = min(dp[j], dp[j - h] + c);
            }
        }
    }

    for (int i = tot; i >= 0; --i) {
        if (dp[i] != INF) {
            return void(cout << i << endl);
        }
    }
}

const int TESTCASES = 1;
signed main() {
    // print("Leeking"); // Yes, it works and yes, it's Python

    int TTT = 1;
    if (TESTCASES) cin >> TTT;
    while (TTT--) solve();
    return 0;
}