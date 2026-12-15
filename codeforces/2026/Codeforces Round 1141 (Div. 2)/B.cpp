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

long long binpow(long long a, long long b) {
    long long res = 1;
    while (b > 0) {
        if (b & 1)
            res = res * a;
        a = a * a;
        b >>= 1;
    }
    return res;
}

void solve() {
    int a, b; cin >> a >> b;
    if (a == b) {
        return void(cout << -1 << endl);
    }
    map<int, int> freqA, freqB;
    for (int i = 2; i * i <= a; ++i) {
        while (a % i == 0) {
            freqA[i]++;
            a /= i;
        }
    }
    if (a > 1) freqA[a]++;
    for (int i = 2; i * i <= b; ++i) {
        while (b % i == 0) {
            freqB[i]++;
            b /= i;
        }
    }
    if (b > 1) freqB[b]++;
    
    int ans = LLONG_MAX;
    for (auto &[key, cnt] : freqA) {
        int other = freqB.count(key) ? freqB[key] : 0;
        if (cnt != other) {
            ans = min(ans, binpow(key, min(cnt, other) + 1));
        }
    }
    for (auto &[key, cnt] : freqB) {
        int other = freqA.count(key) ? freqA[key] : 0;
        if (cnt != other) {
            ans = min(ans, binpow(key, min(cnt, other) + 1));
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