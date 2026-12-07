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
    s = " " + s;
    vector<int> a(n + 1, 1);
    
    bool flag = true;
    while (flag) {
        flag = false;
        for (int i = 1; i < n; ++i) {
            int x = a[i], y = a[i + 1];
            if (s[i] == '=') {
                a[i] = a[i + 1] = max(a[i], a[i + 1]);
            }
            if (s[i] == 'R') {
                a[i + 1] = max(a[i + 1], a[i] + 1);
            }
            if (s[i] == 'L') {
                a[i] = max(a[i], a[i + 1] + 1);
            }
            if (a[i] != x or a[i + 1] != y) flag = true;
        }
    }

    for (int i = 1; i <= n; ++i) {
        cout << a[i] << " \n"[i == n];
    }
}

const int TESTCASES = 0;
signed main() {
    // print("Leeking"); // Yes, it works and yes, it's Python

    int TTT = 1;
    if (TESTCASES) cin >> TTT;
    while (TTT--) solve();
    return 0;
}