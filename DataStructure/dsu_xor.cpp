struct DSU {
    int n;
    vector<int> par, sz, xr;
    vector<pair<int&, int>> hist;
    int bad = 0;

    DSU() {}
    void init(int _n) {*this = DSU(_n);}
    DSU(int _n) : n(_n), par(n + 5), sz(n + 5, 1), xr(n + 5, 0) {
        iota(all(par), 0);
    }

    void set(int &x, int y) {
        hist.push_back({x, x});
        x = y;
    }

    // {rep, xor to rep}
    pii findSet(int u) {
        if (u == par[u]) return {u, 0};
        pii info = findSet(par[u]);
        return {info.fi, xr[u] ^ info.se}; 
    }

    void unite(int u, int v, int w) {
        pii info_u = findSet(u), info_v = findSet(v);
        u = info_u.fi; int du = info_u.se;
        v = info_v.fi; int dv = info_v.se;
        if (u == v) {
            set(bad, bad + (int)((du ^ dv) != w));
            return;
        }

        if (sz[u] < sz[v]) {
            swap(u, v);
            swap(du, dv);
        }

        set(sz[u], sz[u] + sz[v]);
        set(par[v], u);
        set(xr[v], du ^ dv ^ w);
    }

    int snapshot() {return SZ(hist);}
    void rollback(int snap) {
        while (SZ(hist) > snap) {
            pair<int&, int> cur = hist.back();
            cur.fi = cur.se;
            hist.pop_back();
        }
    }

    bool bipartite() {return bad == 0;}
};