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
    vector<int> p(n);
    for (auto &v : p) cin >> v;
    int k; cin >> k;

    auto gen = [&](const vector<int>& primes) -> vector<int> {
        vector<int> v = {1};
        for (int q : primes)
            for (int i = 0; i < v.size(); i++)
                if (v[i] <= INF / q)
                    v.push_back(v[i] * q);
        sort(all(v));
        return v;
    };

    vector<int> g[2];
    for (int i = 0; i < n; i++) g[i % 2].push_back(p[i]);
    vector<int> A = gen(g[0]);
    vector<int> B = gen(g[1]);

    auto countLE = [&](int x) {
        int res = 0, j = (int) B.size();
        for (int a : A) {
            int lim = x / a;
            while (j > 0 and B[j - 1] > lim) j--;
            if (j == 0) break;
            res += j;
        }
        return res;
    };

    int l = 1, r = INF;
    int mid, ans;
    while (l <= r) {
        mid = l + (r - l) / 2;
        if (countLE(mid) >= k) {
            ans = mid;
            r = mid - 1;
        }
        else l = mid + 1;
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