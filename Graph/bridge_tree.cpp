// 1-indexed
// Disconnected graph -> OK
// Multiple edges, self-loops -> OK

const int MAXN = (int)2e5 + 5;
const int MAXM = (int)2e5 + 5;

int n, m, low[MAXN], num[MAXN], comp[MAXN], timer = 0, numComp = 0;
bool bridge[MAXM];
vector<pii> adj[MAXN];
vector<int> vertices[MAXN];

void init() {
    cin >> n >> m;
    for (int i = 1; i <= m; ++i) {
        int u, v; cin >> u >> v;
        adj[u].push_back({v, i});
        adj[v].push_back({u, i});
    }
}

void dfs(int u, int par) {
    num[u] = low[u] = ++timer;
    for (int eid = 0; eid < SZ(adj[u]); ++eid) {
        int v = adj[u][eid].fi, id = adj[u][eid].se;
        if (id == par) continue;
        if (num[v]) minimize(low[u], num[v]);
        else {
            dfs(v, id);
            minimize(low[u], low[v]);
            if (low[v] > num[u]) bridge[id] = 1;
        }
    }
}

void dfsBuild(int u) {
    comp[u] = numComp;
    vertices[numComp].push_back(u);
    for (int eid = 0; eid < SZ(adj[u]); ++eid) {
        int v = adj[u][eid].fi, id = adj[u][eid].se;
        if (comp[v] || bridge[id]) continue;
        dfsBuild(v);
    }
}

void solve() {
    for (int i = 1; i <= n; ++i) if (!num[i]) dfs(i, 0);
    for (int i = 1; i <= n; ++i) if (!comp[i]) {
        ++numComp;
        dfsBuild(i);
    }
    cout << numComp << '\n';
    for (int i = 1; i <= numComp; ++i) {
        cout << SZ(vertices[i]) << ' ';
        for (int u : vertices[i]) cout << u << ' ';
        cout << '\n';
    }
}