// Point add, query sum of vertex values within distance <= k
// Update and query: O(log^2 n)
// Space complexity: O(n log n)
// parInfo[u]: {centroid ancestor, distance}, ordered from u to the centroid root
#include <bits/stdc++.h>
using namespace std;

/* START OF TEMPALTE */

// #define int long long
#define ll long long
#define ull unsigned long long
#define ld long double
#define pii pair<int, int>
#define pll pair<ll, ll>
#define fi first
#define se second
#define popcount __builtin_popcountll
#define all(x) (x).begin(), (x).end()
#define BIT(x, i) (((x) >> (i)) & 1)
#define MASK(x) (1ll << (x))
#define SZ(a) ((int32_t)a.size())

#define debug(a, l, r) {for (int _i = (l); _i <= (r); ++_i) cout << (a)[_i] << ' '; cout << '\n';}

template<class X, class Y>
bool minimize(X &x, const Y &y) {
    if (x > y) {
        x = y;
        return true;
    } else return false;
}

template<class X, class Y>
bool maximize(X &x, const Y &y) {
    if (x < y) {
        x = y;
        return true;
    } else return false;
}

/* END OF TEMPALTE */

struct FenwickTree {
    int n;
    vector<ll> fen;

    FenwickTree() {}
    FenwickTree(int _n) : n(_n), fen(n + 5, 0ll) {}
    void init(int _n) {*this = FenwickTree(_n);}

    void update(int idx, ll v) {
        ++idx;
        for (int i = idx; i <= n; i += i & -i)
            fen[i] += v;
    }

    ll get(int idx) {
        idx = min(idx + 1, n);
        ll sum = 0;
        for (int i = idx; i; i -= i & -i)
            sum += fen[i];
        return sum;
    }
};

const int MAXN = (int)1e5 + 5;
int n, q, a[MAXN], parCentroid[MAXN], sz[MAXN], maxSz[MAXN], maxSubSz[MAXN];
vector<int> adj[MAXN];
bool active[MAXN];
vector<pii> parInfo[MAXN];
FenwickTree fenCnt[MAXN], fenSub[MAXN];

void init() {
    cin >> n >> q;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        active[i] = 1;
    }
    for (int i = 1; i < n; ++i) {
        int u, v; cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
}

void dfs_size(int u, int par = 0) {
    sz[u] = 1;
    for (int v : adj[u]) if (v != par && active[v]) {
        dfs_size(v, u);
        sz[u] += sz[v];
    }
}

int find_centroid(int u, int numNode, int par = 0) {
    for (int v : adj[u]) if (v != par && active[v] && sz[v] > numNode / 2)
        return find_centroid(v, numNode, u);
    return u;
}

void decompose(int u, int par = 0) {
    dfs_size(u);
    int centroid = find_centroid(u, sz[u]);
    parCentroid[centroid] = par;
    active[centroid] = 0;

    function<void(int, int, int)> dfs = [&] (int u, int depth, int parent) {
        parInfo[u].push_back({centroid, depth});
        for (int v : adj[u]) if (v != parent && active[v])
            dfs(v, depth + 1, u);
    };

    dfs(centroid, 0, 0);

    for (int v : adj[centroid])
        if (active[v]) decompose(v, centroid);
}

void update(int u, int delta) {
    for (int i = 0; i < SZ(parInfo[u]); ++i) {
        int c = parInfo[u][i].fi, d = parInfo[u][i].se;
        fenCnt[c].update(d, delta);
        if (i + 1 < SZ(parInfo[u]))
            fenSub[c].update(parInfo[u][i + 1].se, delta);
    }
}

ll query(int u, int k) {
    ll ans = 0;

    for (int i = 0; i < SZ(parInfo[u]); ++i) {
        int c = parInfo[u][i].fi, d = parInfo[u][i].se;
        if (d > k) continue;
        ans += fenCnt[c].get(k - d);
        if (i) ans -= fenSub[parInfo[u][i - 1].fi].get(k - d);
    }

    return ans;
}

void solve() {
    decompose(1);

    for (int u = 1; u <= n; ++u) {
        reverse(all(parInfo[u]));
        // cout << "AT " << i << ":\n";
        // for (auto &e : parInfo[i])
        //     cout << "CENTROID = " << e.fi << ", DISTANCE = " << e.se << '\n';
        for (int i = 0; i < SZ(parInfo[u]); ++i) {
            maximize(maxSz[parInfo[u][i].fi], parInfo[u][i].se);
            if (i + 1 < SZ(parInfo[u]))
                maximize(maxSubSz[parInfo[u][i].fi], parInfo[u][i + 1].se);
        }
    }

    for (int i = 1; i <= n; ++i) {
        fenCnt[i].init(maxSz[i] + 1);
        if (parCentroid[i])
            fenSub[i].init(maxSubSz[i] + 1);
    }

    for (int i = 1; i <= n; ++i) update(i, a[i]);

    while (q--) {
        int type, u, k;
        cin >> type >> u >> k;
        if (type == 1) cout << query(u, k) << '\n';
        else {
            int delta = k - a[u];
            update(u, delta);
            a[u] += delta;
        }
    }
}

signed main() {
    #ifdef NCTHANH
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
    #endif
    ios_base::sync_with_stdio(0);
    cin.tie(nullptr); cout.tie(nullptr);

    init();
    solve();

    return 0;
}