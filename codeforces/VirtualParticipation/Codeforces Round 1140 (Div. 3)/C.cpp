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
    int n, x; cin >> n >> x;
    vector<__uint128_t> a(n);
    for (int i = 0; i < n; ++i) {
        int x; cin >> x;
        a[i] = x;
    }
    str ans(n, '-');
    for (int i = 1; i < n; ++i) {
        if (a[i] >= a[i - 1]) continue;

        if (a[i] * x < a[i - 1] and a[i] + x < a[i - 1]) {
            return void(cout << -1 << endl);
        }

        __uint128_t mul = a[i] * x, add = a[i] + x;
        if (mul >= a[i - 1] and (mul <= add or add < a[i - 1])) {
            ans[i] = '*';
            a[i] = mul;
        }
        else {
            ans[i] = '+';
            a[i] = add;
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