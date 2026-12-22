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

constexpr int dx[] = {-1, 1, 0, 0};
constexpr int dy[] = {0, 0, -1, 1};

constexpr long long INF = 1e18;
constexpr long long MOD = 1e9 + 7;

void solve() {
    int n; cin >> n;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];

    vector<array<int, 2>> dp(n + 1);
    dp[1] = {0, INF};
    dp[2][0] = dp[2][1] = abs(a[1] - a[2]);

    for (int i = 3; i <= n; ++i) {
        dp[i][0] = min(dp[i - 1][0] + abs(a[i - 1] - a[i]), dp[i - 1][1] + abs(a[i - 2] - a[i]));
        dp[i][1] = min(dp[i - 2][0] + abs(a[i - 2] - a[i]),
                       dp[i - 2][1] + abs(a[i - 3] - a[i])) + abs(a[i - 1] - a[i]);
    }

    cout << min(dp[n][0], dp[n][1]) << endl;
}
const int TESTCASES = 1;
signed main() {
    // print("Leeking"); // Yes, it works and yes, it's Python

    int TTT = 1;
    if (TESTCASES) cin >> TTT;
    while (TTT--) solve();
    return 0;
}