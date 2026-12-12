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

void solve() {
    int n; cin >> n;
    vector<array<int, 2>> a(n);
    int mx[2] = {0, 0};
    for (int i = 0; i < n; ++i) {
        cin >> a[i][0] >> a[i][1];
        mx[0] = max(mx[0], a[i][0]);
        mx[1] = max(mx[1], a[i][1]);
    }

    vector<vector<int>> dp(mx[0] + 1, vector<int>(mx[1] + 1));
    for (int i = 0; i < n; ++i) {
        dp[a[i][0]][a[i][1]]++;
    }

    for (int i = 1; i <= mx[0]; ++i) {
        for (int j = 1; j <= mx[1]; ++j) {
            dp[i][j] += max(dp[i - 1][j], dp[i][j - 1]);
        }
    }

    cout << dp[mx[0]][mx[1]] << endl;
}

const int TESTCASES = 1;
signed main() {
    // print("Leeking"); // Yes, it works and yes, it's Python

    int TTT = 1;
    if (TESTCASES) cin >> TTT;
    while (TTT--) solve();
    return 0;
}