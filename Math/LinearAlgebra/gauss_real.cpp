// Solve A * X = b (0-indexed).
// a[i][j]: coefficient of variable j in equation i.
// b[i]: right-hand side of equation i.
// auto [x, h] = gauss(a, b);
// x.empty(): no solution.
// Otherwise, h.empty(): unique solution x.
// General solution: X = x + c[0]*h[0] + ... + c[k-1]*h[k-1].
// k = h.size(), c[i] are arbitrary real numbers.
// O(n * m * min(n, m)).
auto gauss(vector<vector<ld>> a, vector<ld> b) {
    const ld EPS = 1e-9;
    int n = SZ(a), m = SZ(a[0]), rk = 0;
    vector<int> depv, free(m, 1);
    for (int i = 0; i < m && rk < n; ++i) {
        int p = rk;
        for (int j = rk + 1; j < n; ++j)
            if (abs(a[j][i]) > abs(a[p][i])) p = j;
        if (abs(a[p][i]) < EPS) continue;
        swap(a[p], a[rk]); swap(b[p], b[rk]);
        ld inv = 1.0 / a[rk][i];
        for (ld &x : a[rk]) x *= inv;
        b[rk] *= inv;
        for (int j = 0; j < n; ++j) if (j != rk) {
            ld x = a[j][i];
            for (int k = 0; k < m; ++k)
                a[j][k] -= x * a[rk][k];
            b[j] -= x * b[rk];
            a[j][i] = 0;
        }
        depv.push_back(i), free[i] = 0, rk++;
    }

    vector<ld> x;
    vector<vector<ld>> h;
    for (int i = rk; i < n; ++i)
        if (abs(b[i]) > EPS) return make_pair(x, h);
    x.resize(m);
    for (int i = 0; i < rk; ++i) x[depv[i]] = b[i];
    for (int i = 0; i < m; ++i) if (free[i]) {
        h.emplace_back(m), h.back()[i] = 1;
        for (int j = 0; j < rk; ++j)
            h.back()[depv[j]] -= a[j][i];
    }
    return make_pair(x, h);
}