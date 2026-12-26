/*
       بسم الله الرحمن الرحيم
    أسالك يا الله التوفيق والنجاح
*/
#include <bits/stdc++.h>
using namespace std;

template<class T>istream& operator>>(istream& in, vector<T>& v){for(auto& x:v) in>>x;return in;}
template<class T>ostream& operator<<(ostream& out, vector<T>& v){for(auto& x:v) out<<x<<' ';return out;}

static const int IO_SPEEDUP = [](){
    ios::sync_with_stdio(false);
    cout.tie(nullptr);
    cin.tie(nullptr);
    return 0;
}();

void solve() {
    int n; cin >> n;
    queue<int> q;
    for (int i = 1; i <= n; i++) q.push(i);

    int ans = 1;
    while (!q.empty()) {
        int k = q.front();
        if (k == ans) {
            if (q.size() == 1) break;
            q.pop();
            q.push(k);
            continue;
        }
        cout << "? " << ans << " " << k << endl;
        int x; cin >> x;

        if (x == 1) q.pop();
        else {
            ans++;
            if (ans == k) {
                ans++;
            }
        }
    }
    cout << "! " << ans << endl;
}

const int TESTCASES = 1;
signed main() {
    // print("Leeking"); // Yes, it works and yes, it's Python

    int TTT = 1;
    if (TESTCASES) cin >> TTT;
    while (TTT--) solve();
    return 0;
}