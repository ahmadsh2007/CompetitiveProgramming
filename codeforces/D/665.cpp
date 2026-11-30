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

const int N = 2e6 + 10;
vector<int> isPrime(N, 1);
static const int PRECOMPUTE = [](){
    isPrime[0] = isPrime[1] = 0;
    for (int i = 2; i < N; ++i) {
        if (isPrime[i]) {
            for (int j = i * i; j < N; j += i) {
                isPrime[j] = 0;
            }
        }
    }
    return 0;
}();

void solve() {
    int n; cin >> n;
    vector<int> a(n); cin >> a;
    sort(all(a));

    if (n == 1) {
        return void(cout << 1 << endl << a[0] << endl);
    }

    int cnt = 0;
    for (int i = 0; i < n; ++i) {
        if (a[i] == 1) {
            cnt++;
        }
        else break;
    }

    if (cnt >= 2) {
        for (int i = cnt; i < n; ++i) {
            if (isPrime[a[i] + 1]) {
                cout << cnt + 1 << endl;
                for (int i = 0; i < cnt; ++i) cout << 1 << ' ';
                cout << a[i] << endl;
                return;
            }
        }

        cout << cnt << endl;
        for (int i = 0; i < cnt; ++i) {
            cout << 1 << " \n"[i == cnt - 1];
        }
        return;
    }

    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            if (isPrime[a[i] + a[j]]) {
                cout << 2 << endl;
                cout << a[i] << ' ' << a[j] << endl;
                return;
            }
        }
    }
    cout << 1 << endl << a[0] << endl;
}

const int TESTCASES = 0;
signed main() {
    // print("Leeking"); // Yes, it works and yes, it's Python

    int TTT = 1;
    if (TESTCASES) cin >> TTT;
    while (TTT--) solve();
    return 0;
}