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

const long long INF = 1e18;

vector<array<int, 2>> dijkstra(const int start, const int n, const vector<vector<array<int, 2>>>& adj, const vector<int>& a) {
    vector<array<int, 2>> dist(n + 1, {INF, INF});
    priority_queue<array<int, 3>, vector<array<int, 3>>, greater<array<int, 3>>> pq;
    
    dist[start][0] = 0;
    pq.push({0, 0, start});
    if (a[start]) {
        dist[start][1] = 0;
        pq.push({0, 1, start});
    }
    
    while (!pq.empty()) {
        auto [d, s, u] = pq.top();
        pq.pop();

        if (d > dist[u][s]) continue;
        
        if (s == 0 and a[u] and d < dist[u][1]) {
            dist[u][1] = d;
            pq.push({d, 1, u});
        }
        
        for (auto [w, v] : adj[u]) {
            int cost = (s == 1 ? w / 2 : w);
            if (d + cost < dist[v][s]) {
                dist[v][s] = d + cost;
                pq.push({dist[v][s], s, v});
            }
        }
    }
    return dist;
}

void solve() {
    int n, m, h; cin >> n >> m >> h;
    vector<int> a(n + 1);
    for (int i = 0; i < h; ++i) {
        int x; cin >> x;
        a[x] = 1;
    }

    vector<vector<array<int, 2>>> adj(n + 1);
    for (int i = 0; i < m; ++i) {
        int u, v, w; cin >> u >> v >> w;
        adj[u].push_back({w, v});
        adj[v].push_back({w, u});
    }

    auto disA = dijkstra(1, n, adj, a);
    auto disB = dijkstra(n, n, adj, a);

    int ans = INF;
    for (int i = 1; i <= n; ++i) {
        int A = min(disA[i][0], disA[i][1]);
        int B = min(disB[i][0], disB[i][1]);
        ans =   min(ans, max(A, B));
    }

    cout << (ans == INF ? -1 : ans) << endl;
}

const int TESTCASES = 1;
signed main() {
    // print("Leeking"); // Yes, it works and yes, it's Python

    int TTT = 1;
    if (TESTCASES) cin >> TTT;
    while (TTT--) solve();
    return 0;
}