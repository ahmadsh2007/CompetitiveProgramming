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
    vector<int> a(n); cin >> a;

    int tot = accumulate(all(a), 0ll);
    vector<int> pre(n), suf(n);
    pre[0] = a[0];
    suf[n - 1] = a[n - 1];
    for (int i = 1; i < n; ++i) {
        pre[i] = pre[i - 1] + a[i];
    }
    for (int i = n - 2; i >= 0; --i) {
        suf[i] = suf[i + 1] + a[i];
    }

    
    // pre[i] * suf[j] = tot - pre[i] - suf[j]
    // (pre[i] + 1) * suf[j] = tot - pre[i]
    map<int, int> freq;
    for (int i = 2; i < n; ++i) {
        freq[suf[i]]++;
    }

    int ans = 0;
    for (int i = 0; i < n - 2; ++i) {
        if ((pre[i] + 1) == 0 and (tot - pre[i]) == 0) {
            ans += n - i - 2;
        }
        else if ((pre[i] + 1) and (tot - pre[i]) % (pre[i] + 1) == 0) {
            int cur = (tot - pre[i]) / (pre[i] + 1);
            ans += freq[cur];
        }

        if (freq[suf[i + 2]]) {
            freq[suf[i + 2]]--;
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