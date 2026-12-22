// 0-indexed points
// Returns O(n) candidate edges {weight, u, v} for Manhattan MST
// Run Kruskal on the returned edges
// Time complexity: O(n log n)

vector<array<ll, 3>> manhattanMST(vector<pii> p) {
    int n = SZ(p);
    vector<int> id(n);
    iota(all(id), 0);
    vector<array<ll, 3>> edges;

    for (int dir = 0; dir < 4; ++dir) {
        sort(all(id), [&](int i, int j) {
            return (ll)p[i].fi + p[i].se < (ll)p[j].fi + p[j].se;
        });

        map<int, int> sweep;
        for (int i : id) {
            for (auto it = sweep.lower_bound(-p[i].se); it != sweep.end();) {
                int j = it->se;
                ll dx = (ll)p[i].fi - p[j].fi;
                ll dy = (ll)p[i].se - p[j].se;

                if (dy > dx) break;

                edges.push_back({dx + dy, i, j});
                sweep.erase(it++);
            }

            sweep[-p[i].se] = i;
        }

        for (auto &x : p)
            if (dir & 1) x.fi = -x.fi;
            else swap(x.fi, x.se);
    }

    return edges;
}