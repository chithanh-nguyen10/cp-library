// 1-indexed
struct Fenwick2D {
    int n;
    vector<vector<ll>> bit;
    vector<vector<int>> f;

    Fenwick2D(int _n) : n(_n), bit(n + 5), f(n + 5) {}

    void fakeAdd (int x, int y) {
        for (int i = x; i <= n; i += i & -i)
            f[i].push_back(y);
    }

    void build() {
        for (int i = 1; i <= n; ++i) {
            f[i].push_back(0);
            sort(all(f[i]));
            f[i].erase(unique(all(f[i])), end(f[i]));
            bit[i].assign(SZ(f[i]), 0);
        }
    }

    void add(int x, int y, ll w) {
        for (int i = x; i <= n; i += i & -i)
            for (int j = lower_bound(all(f[i]), y) - begin(f[i]); j < SZ(f[i]); j += j & -j)
                bit[i][j] += w;
    }

    ll get(int x, int y) {
        ll res = 0;
        for (int i = x; i; i -= i & -i)
            for (int j = upper_bound(all(f[i]), y) - begin(f[i]) - 1; j; j -= j & -j)
                res += bit[i][j];
        return res;
    }
};