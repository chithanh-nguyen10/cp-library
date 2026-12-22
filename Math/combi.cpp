// Name: Combinatorics (based on jiangly's template)
// Warning!!!: Z must be Modint with prime modulus

template<class Z>
struct Comb {
    int n;
    vector<Z> fact, ifact, bell;
    vector<vector<Z>> st1, st2, eul;

    Comb() : n(0), fact{1}, ifact{1}, bell{1} {}
    Comb(int _n) : Comb() {
        init(_n);
    }

    /* FACTORIAL */

    void init(int m) {
        m = min((int64_t)m, Z::getMod() - 1);
        if (m <= n) return;
        fact.resize(m + 1);
        ifact.resize(m + 1);

        for (int i = n + 1; i <= m; ++i)
            fact[i] = fact[i - 1] * Z(i);

        ifact[m] = fact[m].inv();
        for (int i = m; i > n; --i)
            ifact[i - 1] = ifact[i] * Z(i);

        n = m;
    }

    Z fac(int m) {
        if (m > n) init(2 * m);
        return fact[m];
    }

    Z invfac(int m) {
        if (m > n) init(2 * m);
        return ifact[m];
    }

    // n choose m
    Z binom(int n, int m) {
        if (n < m || m < 0) return 0;
        return fac(n) * invfac(m) * invfac(n - m);
    }

    // Number of arrangements of m distinct elements chosen from n elements
    Z arran(int n, int m) {
        if (n < m || m < 0) return 0;
        return fac(n) * invfac(n - m);
    }

    // Distribute n identical apples among m distinct boxes
    // positive = 1: every box must contain at least one apple
    Z distributeApple(int n, int m, bool positive = 0) {
        if (n < 0 || m < 0) return 0;
        if (m == 0) return n == 0;
        if (positive) return binom(n - 1, m - 1);
        return binom(n + m - 1, m - 1);
    }

    /* CATALAN NUMBERS */

    // Number of balanced bracket sequences with n pairs.
    // Number of Dyck paths with n up-steps and n down-steps.
    // Number of ordered binary trees with n nodes.
    // Number of triangulations of a convex (n + 2)-gon (n >= 1).
    // Number of non-crossing perfect matchings of 2n points on a circle.
    // Query - O(1)
    Z catalan(int n) {
        if (n < 0) return 0;
        return binom(2 * n, n) - binom(2 * n, n + 1);
    }

    /* DERANGEMENTS */

    // Number of permutations of n elements with no fixed points
    // D(n) = n * D(n - 1) + (-1)^n
    // O(n) time, O(1) space
    Z derangement(int n) {
        if (n < 0) return 0;
        Z res = 1;
        for (int i = 1; i <= n; ++i) {
            res *= Z(i);
            if (i & 1) res -= Z(1);
            else res += Z(1);
        }
        return res;
    }

    // Number of permutations of n elements with exactly k fixed points
    // O(n - k + 1)
    Z fixedPoints(int n, int k) {
        if (n < k || k < 0) return 0;
        return binom(n, k) * derangement(n - k);
    }

    /* STIRLING NUMBERS OF THE FIRST KIND */

    // Number of permutations of n elements with exactly k cycles
    // Precomputation - O(NK)
    void initStirling1(int N, int K = -1) {
        if (K == -1) K = N;
        K = min(K, N);

        st1.assign(N + 1, vector<Z>(K + 1, 0));
        st1[0][0] = 1;

        for (int i = 1; i <= N; ++i)
            for (int j = 1; j <= min(i, K); ++j)
                st1[i][j] = st1[i - 1][j - 1] + Z(i - 1) * st1[i - 1][j];
    }

    // signedType = 1: signed Stirling number of the first kind
    // Query - O(1)
    Z stirling1(int n, int k, bool signedType = 0) {
        if (n < k || k < 0) return 0;
        assert(n < SZ(st1) && k < SZ(st1[n]));

        Z res = st1[n][k];
        if (signedType && ((n - k) & 1)) res = -res;
        return res;
    }

    /* STIRLING NUMBERS OF THE SECOND KIND */

    // Number of partitions of n distinct elements into k nonempty unlabeled sets
    // Precomputation - O(NK)
    void initStirling2(int N, int K = -1) {
        if (K == -1) K = N;
        K = min(K, N);

        st2.assign(N + 1, vector<Z>(K + 1, 0));
        st2[0][0] = 1;

        for (int i = 1; i <= N; ++i)
            for (int j = 1; j <= min(i, K); ++j)
                st2[i][j] = st2[i - 1][j - 1] + Z(j) * st2[i - 1][j];
    }

    // Query - O(1)
    Z stirling2(int n, int k) {
        if (n < k || k < 0) return 0;
        assert(n < SZ(st2) && k < SZ(st2[n]));

        return st2[n][k];
    }

    // Inclusion-Exclusion without DP - O(k log n)
    Z calcStirling2(ll n, int k) {
        if (n < k || k < 0) return 0;
        init(k);

        Z res = 0;
        for (int i = 0; i <= k; ++i) {
            Z tmp = binom(k, i) * Z(i).pow(n);

            if ((k - i) & 1) res -= tmp;
            else res += tmp;
        }

        return res * invfac(k);
    }

    /* EULERIAN NUMBERS */

    // Number of permutations of n elements with exactly k descents
    // Precomputation - O(NK)
    void initEulerian(int N, int K = -1) {
        if (K == -1) K = max(0, N - 1);
        K = min(K, max(0, N - 1));

        eul.assign(N + 1, vector<Z>(K + 1, 0));
        eul[0][0] = 1;

        for (int i = 1; i <= N; ++i) {
            for (int j = 0; j <= min(i - 1, K); ++j) {
                eul[i][j] = Z(j + 1) * eul[i - 1][j];
                if (j) eul[i][j] += Z(i - j) * eul[i - 1][j - 1];
            }
        }
    }

    // Query - O(1)
    Z eulerian(int n, int k) {
        if (n == 0) return k == 0;
        if (n < 0 || k < 0 || k >= n) return 0;
        assert(n < SZ(eul) && k < SZ(eul[n]));

        return eul[n][k];
    }

    // Inclusion-Exclusion without DP - O(k log n)
    Z calcEulerian(ll n, int k) {
        if (n == 0) return k == 0;
        if (n < 0 || k < 0 || k >= n) return 0;

        init(k + 1);
        Z res = 0, coef = 1;

        for (int i = 0; i <= k + 1; ++i) {
            Z tmp = coef * Z(k + 1 - i).pow(n);

            if (i & 1) res -= tmp;
            else res += tmp;

            if (i < k + 1)
                coef *= (Z(n) + Z(1) - Z(i)) * fac(i) * invfac(i + 1);
        }

        return res;
    }

    /* BELL NUMBERS */

    // Number of partitions of n distinct elements into nonempty unlabeled sets
    // Precomputation - O(N^2) time, O(N) space
    void initBell(int N) {
        int m = SZ(bell);
        if (N < m) return;

        init(N);
        bell.resize(N + 1, 0);

        for (int i = m; i <= N; ++i)
            for (int j = 0; j < i; ++j)
                bell[i] += binom(i - 1, j) * bell[j];
    }

    // Query - O(1)
    Z getBell(int n) {
        if (n < 0) return 0;
        assert(n < SZ(bell));

        return bell[n];
    }

    /* BOUNDED PATHS */

    // Start at height 0, take exactly x up-steps and y down-steps
    // No bound - O(1)
    Z unboundedPath(int x, int y) {
        if (x < 0 || y < 0) return 0;
        return binom(x + y, x);
    }

    // Height is always >= d - O(1)
    Z lowerBoundedPath(int x, int y, int d) {
        if (x < 0 || y < 0 || d > 0 || x - y < d) return 0;
        if (d <= -y) return unboundedPath(x, y);

        int n = x + y;
        return binom(n, x) - binom(n, x + 1 - d);
    }

    // Height is always <= u - O(1)
    Z upperBoundedPath(int x, int y, int u) {
        if (x < 0 || y < 0 || u < 0 || x - y > u) return 0;
        if (u >= x) return unboundedPath(x, y);

        int n = x + y;
        return binom(n, x) - binom(n, x - u - 1);
    }

    // Height is always in [d, u] - O((x + y) / (u - d + 2) + 1)
    Z boundedPath(int x, int y, int d, int u) {
        if (x < 0 || y < 0 || d > 0 || u < 0 || x - y < d || x - y > u)
            return 0;

        if (d <= -y) return upperBoundedPath(x, y, u);
        if (u >= x) return lowerBoundedPath(x, y, d);

        int n = x + y;
        ll len = (ll)u - d + 2;
        Z res = 0;

        for (ll k = -n / len - 2; k <= n / len + 2; ++k) {
            ll a = x + k * len;
            ll b = x + 1 - d + k * len;

            if (0 <= a && a <= n) res += binom(n, a);
            if (0 <= b && b <= n) res -= binom(n, b);
        }

        return res;
    }
};