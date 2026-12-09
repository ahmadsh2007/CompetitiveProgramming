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

    vector<int> sa, sb;
    for (int i = 0; i < (1 << n / 2); ++i) {
        int tot = 0;
        for (int j = 0; j < n / 2; ++j) {
            if ((i >> j) & 1) {
                tot += a[j];
            }
        }
        sa.push_back(tot);
    }

    for (int i = 0; i < (1 << (n + 1) / 2); ++i) {
        int tot = 0;
        for (int j = 0; j < (n + 1) / 2; ++j) {
            if ((i >> j) & 1) {
                tot += a[j + n / 2];
            }
        }
        sb.push_back(tot);
    }

    sort(all(sa));
    sort(all(sb));

    auto count = [&](int x) -> int {
        int cnt = 0, j = (int) sb.size() - 1;
        for (int i = 0; i < (int) sa.size(); ++i) {
            while (j >= 0 and sa[i] + sb[j] > x) --j;
            if (j < 0) break;
            cnt += j + 1;
        }
        return cnt - 1;
    };

    int l = 1, r = accumulate(all(a), 0ll);
    int mid, cnt = 0;
    while (l < r) {
        mid = l + (r - l) / 2;
        int cntMid = count(mid);
        if (cntMid - cnt > mid - l + 1) {
            r = mid;
        }
        else {
            l = mid + 1;
            cnt = cntMid;
        }
    }

    vector<pair<int, int>> hits;
    for (int i = 0; i < (1 << n / 2) and hits.size() < 2; ++i) {
        int tot = 0;
        for (int j = 0; j < n / 2; ++j) {
            if ((i >> j) & 1) tot += a[j];
        }
        int ways = upper_bound(all(sb), l - tot) - lower_bound(all(sb), l - tot);
        if (ways) hits.push_back({i, l - tot});
    }

    vector<int> ans;
    for (int i = 0; i < (1 << (n + 1) / 2) and ans.size() < 2; ++i) {
        int tot = 0;
        for (int j = 0; j < (n + 1) / 2; ++j) {
            if ((i >> j) & 1) tot += a[j + n / 2];
        }
        for (auto& [mask_a, need] : hits) {
            if (need == tot) {
                ans.push_back(mask_a | (i << (n / 2)));
                if (ans.size() == 2) break;
            }
        }
    }

    int common = ans[0] & ans[1];
    for (int m : {ans[0] ^ common, ans[1] ^ common}) {
        vector<int> res;
        for (int i = 0; i < n; ++i) {
            if ((m >> i) & 1) res.push_back(a[i]);
        }
        cout << res.size() << endl << res << endl;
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