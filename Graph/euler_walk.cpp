// 1-indexed vertices and edges
// Directed graph, multiple edges, self-loops -> OK
// Time complexity: O(n + m)

void solve() {
    int n, m; cin >> n >> m;
    vector<vector<pii>> adj(n + 5);
    vector<bool> used(m + 5, 0);
    vector<int> in(n + 5, 0), out(n + 5, 0);

    for (int i = 1; i <= m; ++i) {
        int u, v; cin >> u >> v;
        adj[u].push_back({v, i});
        ++out[u]; ++in[v];
    }

    int s = -1, cntStart = 0, cntEnd = 0;
    for (int i = 1; i <= n; ++i) {
        if (out[i] - in[i] == 1) {
            s = i;
            ++cntStart;
        } else if (in[i] - out[i] == 1) ++cntEnd;
        else if (in[i] != out[i]) {
            cout << "No\n";
            return;
        }
    }

    if (cntStart != cntEnd || cntStart > 1) {
        cout << "No\n";
        return;
    }

    if (s == -1) {
        s = 1;
        for (int i = 1; i <= n; ++i) if (out[i]) {
            s = i;
            break;
        }
    }

    vector<int> path, path_edge;
    function<void(int)> dfs = [&] (int u) {
        while (!adj[u].empty()) {
            int v = adj[u].back().fi, id = adj[u].back().se;
            adj[u].pop_back();
            if (used[id]) continue;
            used[id] = 1;
            dfs(v);
            path_edge.push_back(id);
        }
        path.push_back(u);
    };

    dfs(s);
    if (SZ(path) != m + 1) {
        cout << "No\n";
        return;
    }

    reverse(all(path));
    reverse(all(path_edge));

    cout << "Yes\n";
    for (int u : path) cout << u << ' ';
    cout << '\n';
    for (int id : path_edge) cout << id << ' ';
    cout << '\n';
}

// Undirected graph:
// - Add each edge to both adjacency lists with the same edge ID.
// - Replace in[], out[] with deg[]. Require exactly 0 or 2 odd-degree vertices.
// - Start at an odd-degree vertex if one exists, otherwise any non-isolated vertex.
// - Keep dfs() and the connectivity check unchanged.