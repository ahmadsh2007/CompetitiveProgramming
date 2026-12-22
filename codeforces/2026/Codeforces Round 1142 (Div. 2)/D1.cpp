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
    vector<pair<int, int>> t(n);
    for (auto &[x, h] : t) {
        cin >> x >> h;
    }

    vector<int> v(n);
    for (int i = 0; i < n; ++i) {
        v[i] = t[i].first + t[i].second;
    }

    int cur = v[0];
    for (int i = 1; i < n; ++i) {
        if (v[i] == cur + 1) cur++;
    }

    if (cur < v[n - 1]) {
        return void(cout << -1 << endl);
    }
    cout << max(0ll, v[n - 1] - v[0]) << endl;
}

const int TESTCASES = 1;
signed main() {
    // print("Leeking"); // Yes, it works and yes, it's Python

    int TTT = 1;
    if (TESTCASES) cin >> TTT;
    while (TTT--) solve();
    return 0;
}