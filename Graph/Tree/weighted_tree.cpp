// 1-indexed
// Connected, weighted tree

const int MAXN = (int)2e5 + 5;

int n;
int sz[MAXN], tin[MAXN], tout[MAXN], inv_tin[MAXN], depth[MAXN];
int chain[MAXN], head[MAXN], parent[MAXN], heavy[MAXN];
ll dis[MAXN];
vector<pii> adj[MAXN];

// Build HLD and Euler Tour - O(n)
void build(int root = 1) {
    depth[root] = dis[root] = 0;

    function<void(int, int)> dfs = [&] (int u, int par) {
        sz[u] = 1; parent[u] = par;
        for (pii p : adj[u]) {
            int v = p.fi;
            if (v == par) continue;
            depth[v] = depth[u] + 1;
            dis[v] = dis[u] + p.se;
            dfs(v, u);
            sz[u] += sz[v];
        }
    };

    dfs(root, 0);

    int timer = 0, curChain = 1;
    head[curChain] = root;

    function<void(int, int)> hld = [&] (int u, int par) {
        tin[u] = ++timer;
        inv_tin[timer] = u;
        chain[u] = curChain;

        int nxt = 0;
        for (pii p : adj[u]) {
            int v = p.fi;
            if (v == par) continue;
            if (sz[v] > sz[nxt]) nxt = v;
        }

        heavy[u] = nxt;
        if (nxt) hld(nxt, u);

        for (pii p : adj[u]) {
            int v = p.fi;
            if (v != par && v != nxt) {
                head[++curChain] = v;
                hld(v, u);
            }
        }

        tout[u] = timer;
    };

    hld(root, 0);
}

void init() {
    cin >> n;
    for (int i = 1; i < n; ++i) {
        int u, v, w; cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    build(1);
}

// Lowest common ancestor of u and v - O(log n)
int lca(int u, int v) {
    while (chain[u] != chain[v]) {
        if (chain[u] < chain[v]) swap(u, v);
        u = parent[head[chain[u]]];
    }
    return (depth[u] < depth[v] ? u : v);
}

// Check whether v belongs to the subtree of u - O(1)
bool inSubtree(int u, int v) {
    return tin[u] <= tin[v] && tin[v] <= tout[u];
}

// Check whether w belongs to the path from u to v - O(log n)
bool inPath(int u, int v, int w) {
    int p = lca(u, v);
    return inSubtree(p, w) && (inSubtree(w, u) || inSubtree(w, v));
}

// Weighted distance between u and v - O(log n)
ll dist(int u, int v) {
    return dis[u] + dis[v] - 2 * dis[lca(u, v)];
}

// K-th ancestor of u, returns 0 if nonexistent - O(log n)
int lift(int u, int k) {
    if (k > depth[u] || k < 0) return 0;
    while (u) {
        int hd = head[chain[u]];
        int d = depth[u] - depth[hd];
        if (k <= d) return inv_tin[tin[u] - k];
        k -= d + 1;
        u = parent[hd];
    }
    return 0;
}

// Predecessor of v on the path from u to v - O(log n)
int pred(int u, int v) {
    if (u == v) return 0;
    if (!inSubtree(v, u)) return parent[v];
    return lift(u, depth[u] - depth[v] - 1);
}

// HLD intervals covering the path from u to v - O(log n)
vector<pii> queryPath(int u, int v, bool skippedLCA = 0) {
    vector<pii> res, suf;
    while (chain[u] != chain[v]) {
        if (chain[u] > chain[v]) {
            int hd = head[chain[u]];
            res.push_back({tin[hd], tin[u]});
            u = parent[hd];
        } else {
            int hd = head[chain[v]];
            suf.push_back({tin[hd], tin[v]});
            v = parent[hd];
        }
    }

    int l = min(tin[u], tin[v]) + skippedLCA;
    int r = max(tin[u], tin[v]);
    if (l <= r) res.push_back({l, r});

    reverse(all(suf));
    res.insert(res.end(), all(suf));
    return res;
}

// Virtual tree (vertices, edges par -> child) - O(k log k + k log n)
pair<vector<int>, vector<pii>> getVirtualTree(vector<int> &nodes) {
    if (nodes.empty()) return {{}, {}};

    sort(all(nodes), [&] (int x, int y) {
        return tin[x] < tin[y];
    });

    vector<int> vt_nodes;
    for (int i = 0; i < SZ(nodes) - 1; ++i)
        vt_nodes.push_back(lca(nodes[i], nodes[i + 1]));
    for (int u : nodes) vt_nodes.push_back(u);

    sort(all(vt_nodes), [&] (int x, int y) {
        return tin[x] < tin[y];
    });
    vt_nodes.erase(unique(all(vt_nodes)), end(vt_nodes));

    vector<int> stk = {vt_nodes[0]};
    vector<pii> edges;
    for (int i = 1; i < SZ(vt_nodes); ++i) {
        int v = vt_nodes[i];
        while (!stk.empty() && !inSubtree(stk.back(), v)) stk.pop_back();
        int u = stk.back();
        edges.push_back({u, v});
        stk.push_back(v);
    }

    return make_pair(vt_nodes, edges);
}