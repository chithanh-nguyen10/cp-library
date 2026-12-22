// 1-indexed vertices, 0-indexed edge IDs
// MaxFlow<ll> mf(n); addEdge(u, v, cap) returns the edge ID.
// For undirected edges, call addEdge() in both directions.
// maxFlow(s, t) returns additional flow; minCut(s, t) returns cut edges.
// edges[id].flow stores current flow; id ^ 1 is the reverse edge ID.
// Complexity: O(n^2*m), but actually O(1).
template<typename T>
struct MaxFlow {
    const T INF = numeric_limits<T>::max() / 2;
    struct Edge {
        int u, v;
        T cap, flow;
    };

    int n, m;
    vector<int> layer, ptr;
    vector<vector<int>> adj;
    vector<Edge> edges;

    MaxFlow(int _n) : n(_n), m(0), layer(n + 5), ptr(n + 5), adj(n + 5) {}

    int addEdge(int u, int v, T cap) {
        adj[u].push_back(m);
        edges.push_back({u, v, cap, 0});
        adj[v].push_back(m + 1);
        edges.push_back({v, u, 0, 0});
        m += 2;
        return m - 2;
    }

    bool bfs(int s, int t) {
        fill(layer.begin(), layer.end(), -1);
        layer[s] = 0; queue<int> qu;
        qu.push(s);

        while (!qu.empty()) {
            int u = qu.front(); qu.pop();
            for (int eid : adj[u]) {
                int v = edges[eid].v;
                T cap = edges[eid].cap, flow = edges[eid].flow;
                if (layer[v] != -1 || flow >= cap) continue;
                layer[v] = layer[u] + 1;
                qu.push(v);
            }
        }

        return layer[t] != -1;
    }

    T dfs(int s, int t, T push) {
        if (s == t) return push;
        for (int &i = ptr[s]; i < (int)adj[s].size(); ++i) {
            int eid = adj[s][i];
            int v = edges[eid].v;
            T cap = edges[eid].cap, flow = edges[eid].flow;
            if (layer[v] != layer[s] + 1 || flow >= cap) continue;
            T newPush = dfs(v, t, min(push, cap - flow));
            if (newPush > 0) {
                edges[eid].flow += newPush;
                edges[eid ^ 1].flow -= newPush;
                return newPush;
            }
        }
        return 0;
    }

    T maxFlow(int s, int t) {
        if (s == t) return 0;
        T res = 0;
        while (bfs(s, t)) {
            fill(ptr.begin(), ptr.end(), 0);
            while (1) {
                T newFlow = dfs(s, t, INF);
                if (newFlow > 0) res += newFlow;
                else break;
            }
        }
        return res;
    }

    vector<pair<int, int>> minCut(int s, int t) {
        vector<pair<int, int>> ans;
        maxFlow(s, t);
        vector<bool> vis(n + 5, 0);
        vis[s] = 1; queue<int> qu;
        qu.push(s);
        while (!qu.empty()) {
            int u = qu.front(); qu.pop();
            for (int eid : adj[u]) {
                int v = edges[eid].v;
                T cap = edges[eid].cap, flow = edges[eid].flow;
                if (vis[v] || flow >= cap) continue;
                vis[v] = 1;
                qu.push(v);
            }
        }
        for (int eid = 0; eid < m; eid += 2) {
            int u = edges[eid].u, v = edges[eid].v;
            if (vis[u] && !vis[v]) ans.push_back({u, v});
        }

        return ans;
    }
};