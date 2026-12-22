// 0-indexed
struct BipartiteMatching {
    int n;
    vector<vector<int>> adj;

    BipartiteMatching(int n) : n(n), adj(n) {}

    void addEdge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // O((V + E) * sqrt(V))
    vector<array<int, 2>> getMCBM() {
        vector<int> color(n, -1);
        function<void(int)> paint = [&](int u) {
            for (int v : adj[u]) {
                if (color[v] == -1) {
                    color[v] = color[u] ^ 1;
                    paint(v);
                }
            }
        };
        for (int u = 0; u < n; u++) {
            if (color[u] == -1) {
                color[u] = 0;
                paint(u);
            }
        }

        vector<int> match(n, -1), dist(n, -1);
        int lim;
        auto bfs = [&]() {
            queue<int> q;
            lim = n + 1;
            for (int u = 0; u < n; u++) {
                if (color[u] == 0 && match[u] == -1) {
                    dist[u] = 0;
                    q.push(u);
                } else dist[u] = -1;
            }
            while (!q.empty()) {
                int u = q.front(); q.pop();
                if (dist[u] >= lim) continue;
                for (int v : adj[u]) {
                    if (match[v] == -1) lim = min(lim, dist[u] + 1);
                    else if (dist[match[v]] == -1) {
                        dist[match[v]] = dist[u] + 1;
                        q.push(match[v]);
                    }
                }
            }
            return lim <= n;
        };

        function<bool(int)> dfs = [&](int u) {
            for (int v : adj[u]) {
                if (match[v] == -1) {
                    if (dist[u] + 1 != lim) continue;
                } else {
                    if (dist[match[v]] != dist[u] + 1 || dist[u] + 1 >= lim) continue;
                    if (!dfs(match[v])) continue;
                }
                match[v] = u; match[u] = v;
                return true;
            }
            dist[u] = -1;
            return false;
        };

        while (bfs()) {
            for (int u = 0; u < n; u++) {
                if (color[u] == 0 && match[u] == -1)
                    dfs(u);
            }
        }

        vector<array<int, 2>> res;
        for (int u = 0; u < n; u++) {
            if (color[u] == 0 && match[u] != -1) {
                res.push_back({ u, match[u] });
            }
        }
        return res;
    }

    /*
    Minimum Vertex Cover (MVC)
    - Give orientation to edges, unmatched edges go left to right, matched edges go right to left.
    - DFS from unmatched nodes of left side.
    - MVC are unvisited nodes of left side, and visited nodes of right side.
    */
    vector<int> getMVC() {
        vector<array<int, 2>> matched_edges = getMCBM();
        vector<int> color(n, -1);
        function<void(int)> paint = [&](int u) {
            for (int v : adj[u]) {
                if (color[v] == -1) {
                    color[v] = color[u] ^ 1;
                    paint(v);
                }
            }
        };
        for (int u = 0; u < n; u++) {
            if (color[u] == -1) {
                color[u] = 0;
                paint(u);
            }
        }

        vector<int> match(n, -1);
        for (array<int, 2> e : matched_edges) {
            int u = e[0], v = e[1];
            match[u] = v;
            match[v] = u;
        }

        vector<bool> vis(n, false);
        function<void(int)> dfs = [&](int u) {
            vis[u] = true;
            if (color[u] == 0) {
                for (int v : adj[u]) {
                    if (v == match[u] || vis[v]) continue;
                    dfs(v);
                }
            } else if (match[u] != -1 && !vis[match[u]]) dfs(match[u]);
        };
        for (int u = 0; u < n; u++)
            if (color[u] == 0 && match[u] == -1 && !vis[u])
                dfs(u);

        vector<int> res;
        for (int u = 0; u < n; u++) {
            if (color[u] == 0) {
                if (!vis[u]) res.push_back(u);
            } else {
                if (vis[u]) res.push_back(u);
            }
        }
        return res;
    }

    // Maximum Independent Set (MIS): Just take the vertices that not in MVC.
};

// Hall's Marriage Theorem:
// - A matching saturating L exists iff |N(S)| >= |S| for every subset S of L.
// - This implies MCBM = |L| - max(|S| - |N(S)|) over all subsets S of L.
// - Equivalently, MCBM = min(|L| - |S| + |N(S)|) over all subsets S of L.