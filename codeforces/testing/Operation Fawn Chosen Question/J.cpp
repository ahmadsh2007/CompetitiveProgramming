#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
struct custom_hash {
    static uint64_t splitmix64(uint64_t x) {
        // http://xorshift.di.unimi.it/splitmix64.c
        x += 0x9e3779b97f4a7c15;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
        x = (x ^ (x >> 27)) * 0x94d049bb133111eb;
        return x ^ (x >> 31);
    }

    size_t operator()(uint64_t x) const {
        // Generates a random seed once per program execution
        static const uint64_t FIXED_RANDOM = std::chrono::steady_clock::now().time_since_epoch().count();
        return splitmix64(x + FIXED_RANDOM);
    }
    // Safe O(1) Map
    // std::unordered_map<long long, int, custom_hash> safe_map;
    // Safe O(1) Set
    // std::unordered_set<long long, custom_hash> safe_set;
    // Fastest, safest map for CP
    // gp_hash_table<long long, int, custom_hash> fast_safe_map;
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
    cin >> t;
    while (t--) {
        int n; cin >> n;
        vector<int> a(n);
        for (auto &x : a) cin >> x;

        if (is_sorted(a.begin(), a.end())) {
            cout << "YES\n0" << endl;
            continue;
        }

        bool p[2] = {false, false};
        for (const int& x : a) {
            p[x % 2] = true;
        }

        if (p[0] and p[1]) {
            vector<int> b = a;
            sort(b.begin(), b.end());
            
            vector<int> ignore(n);
            for (int i = 0; i < n; ++i) {
                if (b[i] == a[i]) {
                    ignore[i] = 1;
                }
            }

            int x = -1, y = -1;
            for (int i = 0; i < n; ++i) {
                if (b[i] % 2 == 1 and x == -1) x = i;
                if (b[i] % 2 == 0 and y == -1) y = i;
            }

            unordered_map<int, unordered_set<int, custom_hash>, custom_hash> pos;
            unordered_set<int, custom_hash> par[2];
            for (int i = 0; i < n; ++i) {
                if (!ignore[i] or i == x or i == y) {
                    par[a[i] % 2].insert(i);
                    pos[a[i]].insert(i);
                }
            }

            vector<array<int, 2>> ans;
            auto swapper = [&](int i, int j) {
                pos[a[i]].erase(i);
                pos[a[j]].erase(j);

                par[a[i] % 2].erase(i);
                par[a[j] % 2].erase(j);
                
                swap(a[i], a[j]);
                
                pos[a[i]].insert(i);
                pos[a[j]].insert(j);
                
                par[a[i] % 2].insert(i);
                par[a[j] % 2].insert(j);

                ans.push_back(array<int, 2>{i + 1, j + 1});
            };

            for (int i = 0; i < n; ++i) {
                if (i == x or i == y or ignore[i]) continue;
                if (a[i] != b[i]) {
                    int j = *pos[b[i]].begin();
                    if ((a[i] + a[j]) % 2) {
                        swapper(i, j);
                    }
                    else {
                        int k = *par[b[i] % 2 == 0].begin();
                        swapper(i, k);
                        swapper(i, j);
                    }
                }
                par[a[i] % 2].erase(i);
                pos[a[i]].erase(i);
            }

            if (a[x] != b[x]) swapper(x, y);

            cout << "YES\n" << (int) ans.size() << endl;
            for (const auto &[u, v] : ans) cout << u << ' ' << v << endl;
        }
        else {
            cout << "NO" << endl;
        }
    }
    return 0;
}