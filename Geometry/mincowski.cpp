// Minkowski sum of two CCW convex polygons without redundant collinear vertices
// Time complexity: O(n + m)

vector<P> minkowskiSum(vector<P> a, vector<P> b) {
    if (a.empty() || b.empty()) return {};

    rotate(a.begin(), min_element(all(a)), a.end());
    rotate(b.begin(), min_element(all(b)), b.end());

    int n = SZ(a), m = SZ(b);
    vector<P> res;
    res.push_back(a[0] + b[0]);

    for (int i = 0, j = 0; i < n || j < m;) {
        P va = a[(i + 1) % n] - a[i % n];
        P vb = b[(j + 1) % m] - b[j % m];

        if (i == n) ++j;
        else if (j == m) ++i;
        else {
            ll cr = va.cross(vb);
            if (cr >= 0) ++i;
            if (cr <= 0) ++j;
        }

        res.push_back(a[i % n] + b[j % m]);
    }

    if (SZ(res) >= 2 && res.front() == res.back()) res.pop_back();
    return res;
}