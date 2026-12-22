const ll INF = (ll)1e18 + 5;

struct Line {
    ll a, b;
    ll calc(ll x) {return a * x + b;}
};

// rev = 0: decreasing slopes for min, increasing slopes for max,
//          increasing query points.
// rev = 1: increasing slopes for min, decreasing slopes for max,
//          decreasing query points.
// queryBS() supports arbitrary query points.
template<bool isMin = 1, bool rev = 0>
struct MonotoneCHT {
    vector<Line> hull;
    int ptr = 0;

    bool better(const Line &l1, const Line &l2, const Line &l3) {
        ld x12 = (ld)(l2.b - l1.b) / (l1.a - l2.a);
        ld x13 = (ld)(l3.b - l1.b) / (l1.a - l3.a);
        return x13 <= x12;
    }

    void add(ll a, ll b) {
        if (!isMin) a = -a, b = -b;
        if (rev) a = -a;
        while (!hull.empty() && hull.back().a == a) {
            if (b <= hull.back().b) hull.pop_back();
            else return;
        }
        hull.push_back({a, b});
        while (SZ(hull) >= 3) {
            int sz = SZ(hull);
            if (better(hull[sz - 3], hull[sz - 2], hull[sz - 1])) {
                hull[sz - 2] = hull.back();
                hull.pop_back();
            } else break;
        }
        if (ptr >= SZ(hull)) ptr = SZ(hull) - 1;
    }

    ll query(ll x) {
        if (hull.empty()) return isMin ? INF : -INF;
        if (rev) x = -x;
        while (ptr + 1 < SZ(hull) && hull[ptr + 1].calc(x) <= hull[ptr].calc(x))
            ++ptr;
        ll res = hull[ptr].calc(x);
        return isMin ? res : -res;
    }

    ll queryBS(ll x) {
        if (hull.empty()) return isMin ? INF : -INF;
        if (rev) x = -x;
        ll res = INF;
        int l = 0, r = SZ(hull) - 1;
        while (l <= r) {
            int mid = (l + r) >> 1;
            minimize(res, hull[mid].calc(x));
            if (mid + 1 < SZ(hull) && hull[mid].calc(x) >= hull[mid + 1].calc(x))
                l = mid + 1;
            else r = mid - 1;
        }
        return isMin ? res : -res;
    }
};