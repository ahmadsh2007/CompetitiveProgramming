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
    int n, m, s; cin >> n >> m >> s;
    vector<int> h(n + 1);
    for (int i = 1; i <= n; ++i) cin >> h[i];
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < m; ++i) {
        int u, v; cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    for (int i = 1; i <= n; ++i) {
        sort(all(adj[i]), [&](int a, int b) {
            return h[a] < h[b];
        });
    }

    vector<int> dist(n + 1, -1);
    vector<int> ptr(n + 1);
    queue<int> q;
    dist[s] = 0;
    q.push(s);

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (const int& v : adj[u]) {
            if (h[v] > h[u]) break;

            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                q.push(v);
            }

            int lim = 2 * h[u] - h[v];
            while (ptr[v] < (int) adj[v].size() and h[adj[v][ptr[v]]] <= lim) {
                int k = adj[v][ptr[v]++];
                if (dist[k] == -1) {
                    dist[k] = dist[u] + 1;
                    q.push(k);
                }
            }
        }
    }

    for (int i = 1; i <= n; ++i) {
        cout << dist[i] << " \n"[i == n];
    }
}

const int TESTCASES = 1;
signed main() {
    // print("Leeking"); // Yes, it works and yes, it's Python

    int TTT = 1;
    if (TESTCASES) cin >> TTT;
    while (TTT--) solve();
    return 0;
}