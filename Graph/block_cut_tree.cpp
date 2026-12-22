// 1-indexed
// Disconnected graph -> OK (Block-Cut Forest)
// Multiple edges -> OK
// Self-loops -> Ignored
// Original vertices: [1, n]
// Biconnected components: [n + 1, numNode]
// numNode <= 2 * n - 1
// u is an articulation point iff SZ(bct[u]) >= 2 (u <= n)
// Every bridge forms a block containing exactly 2 vertices
// BCT is a bipartite forest
// Any two distinct vertices in a BCC of size >= 3 have two internally vertex-disjoint paths.
// For any three distinct vertices u, v, w in the same BCC, there exists a simple u-v path passing through w.
// Two distinct vertices u, v share a BCC iff distBCT(u, v) == 2.
// Every original vertex on the BCT path from u to v belongs to every u-v path in the original graph.
// A simple u-v path passing through w exists iff distBCT(u, w) + distBCT(w, v) <= distBCT(u, v) + 2.
// Time complexity: O(n + m)

const int MAXN = (int)2e5 + 5;
int n, m, num[MAXN], low[MAXN], timer = 0, numNode;
vector<int> adj[MAXN], bct[MAXN << 1], stk;

void init() {
    cin >> n >> m;
    for (int i = 1; i <= m; ++i) {
        int u, v; cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    numNode = n;
}

void dfs(int u, int par = 0) {
    num[u] = low[u] = ++timer;
    stk.push_back(u);

    bool backed = 0;
    for (int v : adj[u]) {
        if (v == par && !backed) {
            backed = 1;
            continue;
        }

        if (num[v]) minimize(low[u], num[v]);
        else {
            dfs(v, u);
            minimize(low[u], low[v]);
            if (low[v] >= num[u]) {
                ++numNode;
                int w;
                do {
                    w = stk.back();
                    stk.pop_back();
                    bct[numNode].push_back(w);
                    bct[w].push_back(numNode);
                } while (w != v);
                bct[numNode].push_back(u);
                bct[u].push_back(numNode);
            }
        }
    }
}

void solve() {
    for (int i = 1; i <= n; ++i) if (!num[i]) {
        dfs(i);
        stk.clear();
    }
}