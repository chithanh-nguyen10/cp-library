// 1-indexed, Euler Tour of length 2 * n
// Each vertex appears exactly twice
struct MoOnTree {
    int timer = 0;
    vector<int> tin, tout, euler;

    MoOnTree(int n) : tin(n + 5), tout(n + 5), euler(2 * n + 5) {}

    void dfs(int u, int par = 0) {
        tin[u] = ++timer;
        euler[timer] = u;
        for (int v : adj[u]) if (v != par)
            dfs(v, u);
        tout[u] = ++timer;
        euler[timer] = u;
    }

    // Returns {l, r, extra vertex}, 0 if no extra vertex
    array<int, 3> query(int u, int v) {
        if (tin[u] > tin[v]) swap(u, v);
        int p = lca(u, v);
        if (p == u) return {tin[u], tin[v], 0};
        return {tout[u], tin[v], p};
    }
};

// Run Mo on the Euler Tour of length 2 * n.
// A vertex belongs to the path iff it appears an odd number of times
// in the current range, excluding the extra vertex.
// Both add(p) and del(p) toggle the state of euler[p].
// If the extra vertex is nonzero, temporarily add it before get()
// and remove it immediately afterwards.
// Time complexity: O((n + q) * sqrt(n)) + LCA queries.