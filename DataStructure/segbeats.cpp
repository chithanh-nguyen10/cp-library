const ll INF = (ll)1e15 + 5;
struct Node {
    ll sum, lazy;
    ll max1, max2, maxc;
    ll min1, min2, minc;

    Node(ll x = INF) {
        sum = max1 = min1 = x;
        lazy = 0;
        max2 = -INF; min2 = INF;
        maxc = minc = 1;
    }

    Node operator + (const Node &other) const {
        Node res;
        res.sum = sum + other.sum;
        res.lazy = 0;

        res.max1 = max(max1, other.max1);
        res.max2 = max(max1 == res.max1 ? max2 : max1, other.max1 == res.max1 ? other.max2 : other.max1);
        res.maxc = (max1 == res.max1 ? maxc : 0) + (other.max1 == res.max1 ? other.maxc : 0);

        res.min1 = min(min1, other.min1);
        res.min2 = min(min1 == res.min1 ? min2 : min1, other.min1 == res.min1 ? other.min2 : other.min1);
        res.minc = (min1 == res.min1 ? minc : 0) + (other.min1 == res.min1 ? other.minc : 0);

        return res;
    }
};

struct SegmentTree {
    int n;
    vector<Node> seg;

    SegmentTree(int _n, ll a[]) : n(_n), seg(4 * n + 5) {
        function<void(int, int, int)> build = [&] (int id, int l, int r) {
            if (l == r) return seg[id] = Node(a[l]), void();
            int mid = (l + r) >> 1;
            build(id << 1, l, mid);
            build(id << 1 | 1, mid + 1, r);
            seg[id] = seg[id << 1] + seg[id << 1 | 1];
        };
        build(1, 1, n);
    }

    void applyChmin(int id, ll x) {
        if (seg[id].max1 <= x) return;
        seg[id].sum += (x - seg[id].max1) * seg[id].maxc;

        if (seg[id].min1 == seg[id].max1) seg[id].min1 = x;
        else if (seg[id].min2 == seg[id].max1) seg[id].min2 = x;
        seg[id].max1 = x;
    }

    void applyChmax(int id, ll x) {
        if (seg[id].min1 >= x) return;
        seg[id].sum += (x - seg[id].min1) * seg[id].minc;

        if (seg[id].max1 == seg[id].min1) seg[id].max1 = x;
        else if (seg[id].max2 == seg[id].min1) seg[id].max2 = x;
        seg[id].min1 = x;
    }

    void applyAdd(int id, int l, int r, ll x) {
        seg[id].sum += x * (r - l + 1);
        seg[id].max1 += x;
        if (seg[id].max2 != -INF) seg[id].max2 += x;
        seg[id].min1 += x;
        if (seg[id].min2 != INF) seg[id].min2 += x;
        seg[id].lazy += x;
    }
    
    void push(int id, int l, int r) {
        if (l == r) return;
        int mid = (l + r) >> 1;
        if (seg[id].lazy != 0) {
            applyAdd(id << 1, l, mid, seg[id].lazy);
            applyAdd(id << 1 | 1, mid + 1, r, seg[id].lazy);
            seg[id].lazy = 0;
        }

        applyChmin(id << 1, seg[id].max1);
        applyChmin(id << 1 | 1, seg[id].max1);
        applyChmax(id << 1, seg[id].min1);
        applyChmax(id << 1 | 1, seg[id].min1);
    }

    void chmin(int id, int l, int r, int u, int v, ll x) {
        if (v < l || r < u || seg[id].max1 <= x) return;
        if (u <= l && r <= v && x > seg[id].max2)
            return applyChmin(id, x), void();
        push(id, l, r);
        int mid = (l + r) >> 1;
        chmin(id << 1, l, mid, u, v, x);
        chmin(id << 1 | 1, mid + 1, r, u, v, x);
        seg[id] = seg[id << 1] + seg[id << 1 | 1];
    }

    void chmax(int id, int l, int r, int u, int v, ll x) {
        if (v < l || r < u || seg[id].min1 >= x) return;
        if (u <= l && r <= v && x < seg[id].min2)
            return applyChmax(id, x), void();
        push(id, l, r);
        int mid = (l + r) >> 1;
        chmax(id << 1, l, mid, u, v, x);
        chmax(id << 1 | 1, mid + 1, r, u, v, x);
        seg[id] = seg[id << 1] + seg[id << 1 | 1];
    }

    void rangeAdd(int id, int l, int r, int u, int v, ll x) {
        if (v < l || r < u) return;
        if (u <= l && r <= v) return applyAdd(id, l, r, x), void();
        push(id, l, r);
        int mid = (l + r) >> 1;
        rangeAdd(id << 1, l, mid, u, v, x);
        rangeAdd(id << 1 | 1, mid + 1, r, u, v, x);
        seg[id] = seg[id << 1] + seg[id << 1 | 1];
    }

    ll getSum(int id, int l, int r, int u, int v) {
        if (v < l || r < u) return 0ll;
        if (u <= l && r <= v) return seg[id].sum;
        push(id, l, r);
        int mid = (l + r) >> 1;
        return getSum(id << 1, l, mid, u, v) + getSum(id << 1 | 1, mid + 1, r, u, v);
    } 

    void chmin(int u, int v, ll x) {chmin(1, 1, n, u, v, x);}
    void chmax(int u, int v, ll x) {chmax(1, 1, n, u, v, x);}
    void rangeAdd(int u, int v, ll x) {rangeAdd(1, 1, n, u, v, x);}
    ll getSum(int u, int v) {return getSum(1, 1, n, u, v);}
};  