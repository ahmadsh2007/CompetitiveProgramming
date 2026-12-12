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
    str s; cin >> s;
    int cnt[4] = {0, 0, 0, 0};
    vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        if (s[i] == 'L') a[i] = 0;
        if (s[i] == 'R') a[i] = 1;
        if (s[i] == 'U') a[i] = 2;
        if (s[i] == 'D') a[i] = 3;
    }

    // L = 0, R = 1, U = 2, D = 3
    int ans = 0;
    for (int i = 0; i < n; ++i) {
        if (!i) {
            cnt[a[i]] = 1;
            continue;
        }

        if (a[i] % 2) {
            ans += cnt[a[i] - 1];
            cnt[a[i]] += cnt[a[i] - 1];
            cnt[a[i] - 1] = 0;
        }
        else {
            ans += cnt[a[i] + 1];
            cnt[a[i]] += cnt[a[i] + 1];
            cnt[a[i] + 1] = 0;
        }

        for (int j = 0; j < 4; ++j) {
            if (a[i] == j) cnt[j]++;
            else cnt[j] = 0;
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