// Input: convex polygon with n vertices and non-crossing distinct diagonals.
// Output: regions[i] contains vertices of region i, adj is the region tree.
// 1-indexed vertices and regions
// Time complexity: O(n + m log m)

void ConstructTreeFromPlanar(int n, vector<pii> cut,
                             vector<vector<int>> &regions, vector<vector<int>> &adj) {
    using Event = array<int, 4>; // (type, l, r, id)

    cut.push_back({1, n});
    int m = SZ(cut);

    regions.assign(m + 1, {});
    adj.assign(m + 1, {});
    vector<vector<Event>> evts(n + 1);

    for (int i = 0; i < m; ++i) {
        int l = cut[i].fi, r = cut[i].se;
        if (l > r) swap(l, r);

        evts[l].push_back({1, l, r, i + 1});
        evts[r].push_back({-1, l, r, i + 1});
    }

    vector<int> regs, vertices;

    for (int i = 1; i <= n; ++i) {
        sort(all(evts[i]), [&] (Event a, Event b) {
            if (a[0] != b[0]) return a[0] < b[0];
            if (a[0] == 1) return a[2] > b[2];
            return a[1] > b[1];
        });

        vertices.push_back(i);
        for (Event e : evts[i]) {
            if (e[0] == 1) regs.push_back(e[3]);
            else {
                while (!vertices.empty() && vertices.back() >= e[1]) {
                    int v = vertices.back();
                    vertices.pop_back();
                    regions[e[3]].push_back(v);
                }

                vertices.push_back(e[1]);
                vertices.push_back(i);

                regs.pop_back();
                if (regs.empty()) continue;

                adj[regs.back()].push_back(e[3]);
                adj[e[3]].push_back(regs.back());
            }
        }
    }
}