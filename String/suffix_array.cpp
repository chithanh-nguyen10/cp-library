// 0-indexed
// sa[i] = starting position of the i-th suffix
// rk[i] = rank of suffix s[i..]

struct SuffixArray {
    int n;
    string s;
    vector<int> sa, rk;

    // O(n log n)
    SuffixArray(const string &_s) : n(_s.size()), s(_s) {
        int N = n + 1;
        vector<int> a(N), p(N), c(N), np(N), nc(N), cnt(N);
        for (int i = 0; i < n; ++i) a[i] = (unsigned char)s[i] + 1;

        iota(p.begin(), p.end(), 0);
        sort(p.begin(), p.end(), [&](int i, int j) {
            return a[i] < a[j];
        });

        for (int i = 1; i < N; ++i)
            c[p[i]] = c[p[i - 1]] + (a[p[i]] != a[p[i - 1]]);

        for (int len = 1; len < N; len <<= 1) {
            for (int i = 0; i < N; ++i)
                np[i] = (p[i] - len + N) % N;

            fill(cnt.begin(), cnt.end(), 0);
            for (int x : np) ++cnt[c[x]];
            for (int i = 1; i < N; ++i) cnt[i] += cnt[i - 1];
            for (int i = N - 1; i >= 0; --i)
                p[--cnt[c[np[i]]]] = np[i];

            for (int i = 1; i < N; ++i) {
                pair<int, int> x = {c[p[i]], c[(p[i] + len) % N]};
                pair<int, int> y = {c[p[i - 1]], c[(p[i - 1] + len) % N]};
                nc[p[i]] = nc[p[i - 1]] + (x != y);
            }

            c.swap(nc);
        }

        sa.assign(p.begin() + 1, p.end());
        rk.resize(n);
        for (int i = 0; i < n; ++i) rk[sa[i]] = i;
    }

    // O(n)
    // lcp[0] = 0
    // lcp[i] = LCP(s[sa[i - 1]..], s[sa[i]..]), i >= 1
    vector<int> get_lcp() const {
        vector<int> lcp(n);
        for (int i = 0, h = 0; i < n; ++i) {
            if (rk[i] == 0) continue;
            int j = sa[rk[i] - 1];
            while (i + h < n && j + h < n && s[i + h] == s[j + h]) ++h;
            lcp[rk[i]] = h;
            if (h) --h;
        }
        return lcp;
    }

    // For l < r, LCP(s[sa[l]..], s[sa[r]..]) = min(lcp[l + 1..r]).
    // Can be combined with an RMQ data structure for fast LCP queries.
};