// line/segment add, min point query
const ll INF = (ll)4e18 + 5;
struct Line {
    ll a, b;
    Line(ll _a = 0, ll _b = INF) : a(_a), b(_b) {}
    ll calc(ll x) {return a * x + b;}
};

struct LiChao {
    int n;
    vector<ll> x;
    vector<Line> lichao;

    LiChao(vector<ll> &dom) : x(dom) {
        sort(x.begin(), x.end());
        x.erase(unique(x.begin(), x.end()), x.end());
        n = x.size();
        lichao.resize(4 * n + 5);
    }

    void addLine(int id, int l, int r, Line e) {
        int mid = (l + r) >> 1;
        if (e.calc(x[mid]) < lichao[id].calc(x[mid]))
            swap(e, lichao[id]);
        if (l == r || lichao[id].a == e.a) return;
        if (e.a > lichao[id].a) addLine(id << 1, l, mid, e);
        else addLine(id << 1 | 1, mid + 1, r, e);
    }

    void addSegment(int id, int l, int r, int u, int v, Line e) {
        if (v < l || r < u) return;
        if (u <= l && r <= v) {
            addLine(id, l, r, e);
            return;
        }
        int mid = (l + r) >> 1;
        addSegment(id << 1, l, mid, u, v, e);
        addSegment(id << 1 | 1, mid + 1, r, u, v, e);
    }

    ll query(int id, int l, int r, int pos) {
        ll res = lichao[id].calc(x[pos]);
        int mid = (l + r) >> 1;
        if (l == r) return res;
        if (pos <= mid) res = min(res, query(id << 1, l, mid, pos));
        else res = min(res, query(id << 1 | 1, mid + 1, r, pos));
        return res;
    }

    void addLine(Line e) {addLine(1, 0, n - 1, e);}
    void addSegment(int l, int r, Line e) {
        int ql = lower_bound(x.begin(), x.end(), l) - x.begin();
        int qr = upper_bound(x.begin(), x.end(), r) - x.begin() - 1;
        if (ql > qr) return;
        addSegment(1, 0, n - 1, ql, qr, e);
    }
    ll query(ll val) {
        int pos = lower_bound(x.begin(), x.end(), val) - x.begin();
        assert(pos < n && x[pos] == val);
        return query(1, 0, n - 1, pos);
    }
};