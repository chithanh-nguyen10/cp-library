struct MoUpdate {
    int B, L = 1, R = 0, Tm = -1;
    vector<array<int, 4>> queries;
    vector<pair<int, int>> updates;

    MoUpdate() {}
    void init(int _n) {*this = MoUpdate(_n);}
    MoUpdate(int n) : B(max(1, (int)pow(n, 2.0/3))) {}

    void add(int p) {
        // Add a[p] to the current range
    }

    void del(int p) {
        // Remove a[p] from the current range
    }

    int get() {
        // Return the answer for the current range
        return 0;
    }

    void query(int l, int r) {
        queries.push_back({l, r, (int)updates.size() - 1, (int)queries.size() + 1});
    }

    void update(int p, int x) {
        updates.push_back({p, x});
    }

    void change(int t) {
        int p = updates[t].fi;
        if (L <= p && p <= R) del(p);
        swap(a[p], updates[t].se);
        if (L <= p && p <= R) add(p);
    }

    void solve() {
        sort(all(queries), [&] (auto x, auto y) {
            if (x[0] / B != y[0] / B)
                return x[0] / B < y[0] / B;
            if (x[1] / B != y[1] / B)
                return x[1] / B < y[1] / B;
            return x[2] < y[2];
        });

        for (auto q : queries) {
            while (Tm < q[2]) change(++Tm);
            while (Tm > q[2]) change(Tm--);
            while (L > q[0]) add(--L);
            while (R < q[1]) add(++R);
            while (L < q[0]) del(L++);
            while (R > q[1]) del(R--);
            ans[q[3]] = get();
        }
    }

    int qrySize() {return (int)queries.size();}
};