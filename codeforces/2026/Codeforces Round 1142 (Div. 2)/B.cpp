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
    int n, k; cin >> n >> k;
    str s; cin >> s;

    auto check = [&](int w, int l) -> int {
        str ss = s;
        int kk = k;
        if (w and l) {
            ss[n - 1] = 'l';
            ss[n - 2] = 'w';
            kk -= 2;
        } 
        else if (l) {
            ss.back() = 'l'; 
            kk--;
        }
        else if (w) {
            int p;
            for (int i = n - 1; i >= 0; --i) {
                if (ss[i] == 'l') {
                    p = i;
                    break;
                }
            }
            if (p < 1) return 0;
            ss[p - 1] = 'w';
            kk--;
        }
        if (kk < 0) return 0;

        int L = n - 1;
        while (L >= 0 and ss[L] != 'l') L--;
        int W = L - 1;
        while (W >= 0 and ss[W] != 'w') W--;
        if (W < 1) return 0;

        int o = 0;
        for (int i = 0; i < W; ++i) o += (ss[i] == 'o');
        o = min(W, o + kk);
        return o ? o + 2 : 0;
    };

    int ans = 0;
    for (int i = 0; i < 4; ++i) {
        // i = 0, no w, no l
        // i = 1, no w, l
        // i = 2, w, no l
        // i = 3, w, l
        ans = max(ans, check((i == 1 or i == 2 ? 1 : 0), (i == 1 or i == 3) ? 1 : 0));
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