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
    int n, m, k; cin >> n >> m >> k;
    vector<vector<int>> g(n + 2, vector<int>(m + 2));
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            cin >> g[i][j];
        }
    }

    int limit = (n + m + 2) / 2;
    int ans = 0;
    map<pair<int, int>, int> freq;
    auto bfs = [&](this auto&& self, int r, int c, int v, int dx, int dy) -> void {
        if (r + c == limit) {
            if (dx == 1) freq[{r, v}]++;
            else {
                auto it = freq.find({r, v ^ k ^ g[r][c]});
                if (it != freq.end()) ans += it->second;
            }
            return;
        }
        if (r + dx >= 1 and r + dx <= n) self(r + dx, c, v ^ g[r + dx][c], dx, dy);
        if (c + dy >= 1 and c + dy <= m) self(r, c + dy, v ^ g[r][c + dy], dx, dy);
    };

    bfs(1, 1, g[1][1], 1, 1);
    bfs(n, m, g[n][m], -1, -1);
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