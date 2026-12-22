// comp is reverse topological order
struct SCC {
    int n, numComp;
    vector<int> num, low, stk, comp;
    vector<vector<int>> adj;

    SCC() {}
    void init(int _n) {*this = SCC(_n);}
    SCC(int _n) : n(_n), numComp(0), num(n + 5), low(n + 5), comp(n + 5), adj(n + 5) {}

    void addEdge(int u, int v) {adj[u].push_back(v);}

    void build() {
        int timer = 0;
        function<void(int)> dfs = [&] (int u) {
            num[u] = ++timer;
            low[u] = timer;
            stk.push_back(u);

            for (int v : adj[u]) {
                if (num[v] == -1) continue;
                if (num[v]) low[u] = min(low[u], num[v]);
                else {
                    dfs(v);
                    low[u] = min(low[u], low[v]);
                }
            }

            if (num[u] == low[u]) {
                ++numComp;
                int v;
                do {
                    v = stk.back();
                    stk.pop_back();
                    num[v] = -1;
                    comp[v] = numComp;
                } while (v != u);
            }
        };

        for (int i = 1; i <= n; ++i) if (!num[i]) {
            dfs(i);
            stk.clear();
        }
    }
};

struct TwoSad {
    int n;
    SCC scc;

    TwoSad(int _n) : n(_n), scc(2 * n) {}

    int getId(int u) {return u > 0 ? 2 * u - 1 : -2 * u;}

    void addClause(int u, int v) {
        scc.addEdge(getId(-u), getId(v));
        scc.addEdge(getId(-v), getId(u));
    }

    void addImply(int u, int v) {
        scc.addEdge(getId(u), getId(v));
        scc.addEdge(getId(-v), getId(-u));
    }

    void build() {scc.build();}

    bool solve(vector<bool> &res) {
        for (int i = 1; i <= n; ++i)
            if (scc.comp[getId(i)] == scc.comp[getId(-i)]) return 0;
        res.assign(n + 5, 0);
        for (int i = 1; i <= n; ++i)
            res[i] = (bool)(scc.comp[getId(i)] < scc.comp[getId(-i)]);
        return 1;
    }
};