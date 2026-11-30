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
    vector<int> a(n); cin >> a;

    vector<int> pre(n), preM(n);
    pre[0] = preM[0] = a[0];
    for (int i = 1; i < n; ++i) {
        preM[i] = max(preM[i - 1], a[i]);
        pre[i] = pre[i - 1] + a[i];
    }

    auto f = [&](int mid) -> bool {
        return mid * (n - 1) >= pre[n - 1];
    };

    int l = preM[n - 1], r = 2e9, mid, cur = r;
    while (l <= r) {
        mid = l + (r - l) / 2;
        if (f(mid)) {
            cur = mid;
            r = mid - 1;
        }
        else {
            l = mid + 1;
        }
    }

    int ans = cur * (n - 1) - pre[n - 1];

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