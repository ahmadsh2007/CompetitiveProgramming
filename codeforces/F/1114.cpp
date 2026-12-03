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

const int MOD = 1e9 + 7;

long long modpow(long long a,long long e,long long mod){long long r=1;while(e){if(e&1)r=r*a%mod;a=a*a%mod;e>>=1;}return r;}

vector<int> primes, inv;
vector<unsigned int> pmask(301, 0);
static const int PRIMES = [](){
    for (int p = 2; p < 300; ++p) {
        bool ok = true;
        for (int d = 2; d * d <= p; ++d) if (p % d == 0) ok = false;
        if (ok) primes.push_back(p), inv.push_back(modpow(p, MOD - 2, MOD));
    }
    for (int v = 1; v <= 300; ++v)
        for (int i = 0; i < (int) primes.size(); ++i)
            if (v % primes[i] == 0) pmask[v] |= 1ULL << i;
    return 0;
}();

using Node = pair<int, unsigned int>;

/**
 * T: Value type stored in segment tree nodes
 * U: Lazy tag / update type
 * Op: Merge operation (T, T) -> T
 * Mapping: Apply tag to a segment value (U, T, int len) -> T
 * Composition: Merge two tags (new_tag, old_tag) -> U
 *
 * Usage Examples:
 * 1. Range Add, Range Sum:
 *    auto op = [](int a, int b) { return a + b; };
 *    auto map = [](int tag, int val, int len) { return val + tag * len; };
 *    auto comp = [](int new_tag, int old_tag) { return new_tag + old_tag; };
 *    LazySegTree<int, int, decltype(op), decltype(map), decltype(comp)> st(n, 0, op, map, comp);
 *
 * 2. Range Assignment, Range Min (No default lazy value needed!):
 *    auto op = [](int a, int b) { return min(a, b); };
 *    auto map = [](int tag, int val, int len) { return tag; };
 *    auto comp = [](int new_tag, int old_tag) { return new_tag; };
 *    LazySegTree<int, int, decltype(op), decltype(map), decltype(comp)> st(n, 2e9, op, map, comp);
 */
template<typename T, typename U, typename Op, typename Mapping, typename Composition>
class LazySegTree {
private:
    int size;
    vector<T> tree;
    vector<U> lazy;
    vector<bool> hasLazy;
    T defVal;
    Op op;
    Mapping mapping;
    Composition comp;

    void apply(int x, int len, const U& tag) {
        tree[x] = mapping(tag, tree[x], len);
        if (hasLazy[x]) lazy[x] = comp(tag, lazy[x]);
        else lazy[x] = tag, hasLazy[x] = true;
    }

    void push(int x, int lx, int rx) {
        if (!hasLazy[x]) return;

        int mid = lx + (rx - lx) / 2;
        apply(2 * x + 1, mid - lx, lazy[x]);
        apply(2 * x + 2, rx - mid, lazy[x]);
        hasLazy[x] = false;
    }

    void pull(int x) {
        tree[x] = op(tree[2 * x + 1], tree[2 * x + 2]);
    }

    void build(int x, int lx, int rx, const vector<T>& a) {
        if (rx - lx == 1) {
            if (lx < (int) a.size()) tree[x] = a[lx];
            return;
        }

        int mid = lx + (rx - lx) / 2;
        build(2 * x + 1, lx, mid, a);
        build(2 * x + 2, mid, rx, a);
        pull(x);
    }

    void update(int l, int r, const U& v, int x, int lx, int rx) {
        if (lx >= r or rx <= l) return;
        if (lx >= l and rx <= r) return apply(x, rx - lx, v);
        
        push(x, lx, rx);

        int mid = lx + (rx - lx) / 2;
        update(l, r, v, 2 * x + 1, lx, mid);
        update(l, r, v, 2 * x + 2, mid, rx);
        pull(x);
    }

    T query(int l, int r, int x, int lx, int rx) {
        if (lx >= r or rx <= l) return defVal;
        if (lx >= l and rx <= r) return tree[x];
        
        push(x, lx, rx);
        int mid = lx + (rx - lx) / 2;
        return op(query(l, r, 2 * x + 1, lx, mid), query(l, r, 2 * x + 2, mid, rx));
    }

public:
    LazySegTree(int n, T defVal, Op op, Mapping mapping, Composition comp) 
        : defVal(defVal), op(op), mapping(mapping), comp(comp) {
        size = 1;
        while (size < n) size *= 2;
        tree.assign(2 * size, defVal);
        lazy.resize(2 * size);
        hasLazy.assign(2 * size, false);
    }

    LazySegTree(const vector<T>& a, T defVal, Op op, Mapping mapping, Composition comp) 
        : LazySegTree(a.size(), defVal, op, mapping, comp) {
        build(0, 0, size, a);
    }

    // Range update: [l, r)
    void update(int l, int r, const U& v) {
        update(l, r, v, 0, 0, size);
    }

    // query function: Range query: [l, r)
    // get function:   Point query: element at position i
    T query(int l, int r) {
        return query(l, r, 0, 0, size);
    }
    T get(int i) {
        return query(i, i + 1);
    }
};

void solve() {
    int n, q; cin >> n >> q;
    vector<Node> a(n + 1, Node{1, 0});
    for (int i = 1; i <= n; ++i) {
        int v; cin >> v;
        a[i] = Node{v, pmask[v]};
    }

    auto op = [](Node a, Node b) {
        return Node{a.first * b.first % MOD, a.second | b.second};
    };
    auto map = [](Node tag, Node val, int len) {
        return Node{val.first * modpow(tag.first, len, MOD) % MOD, val.second | tag.second};
    };
    auto comp = [](Node new_tag, Node old_tag) {
        return Node{new_tag.first * old_tag.first % MOD, new_tag.second | old_tag.second};
    };
    LazySegTree<Node, Node, decltype(op), decltype(map), decltype(comp)> lst(a, Node{1, 0}, op, map, comp);

    while (q--) {
        string op; cin >> op;
        if (op == "TOTIENT") {
            int l, r; cin >> l >> r;
            Node res = lst.query(l, r + 1);
            int ans = res.first;
            for (int i = 0; i < (int) primes.size(); ++i)
                if (res.second >> i & 1)
                    ans = ans * (primes[i] - 1) % MOD * inv[i] % MOD;
            cout << ans << endl;
        }
        else {
            int l, r, x; cin >> l >> r >> x;
            lst.update(l, r + 1, Node{x, pmask[x]});
        }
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