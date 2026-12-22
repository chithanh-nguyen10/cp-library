struct PersistentSeg {
    struct Node {
        int cnt = 0; ll sum = 0;
        int lc = 0, rc = 0;
    };
    int n;
    vector<Node> nodes;
    vector<int> root;

    PersistentSeg() {}
    void init(int _n) {*this = PersistentSeg(_n);}
    PersistentSeg(int _n) : n(_n), nodes(2) {
        root.push_back(1);
    }

    int newNode(Node nw) {
        nodes.push_back(nw);
        return SZ(nodes) - 1;
    }

    int update(int id, int l, int r, int pos, int val) {
        if (l == r) {
            Node nw;
            nw.cnt = nodes[id].cnt + 1;
            nw.sum = nodes[id].sum + val;
            return newNode(nw);
        }

        int mid = (l + r) >> 1;
        Node nw;
        nw.lc = nodes[id].lc; nw.rc = nodes[id].rc;
        if (pos <= mid) nw.lc = update(nodes[id].lc, l, mid, pos, val);
        else nw.rc = update(nodes[id].rc, mid + 1, r, pos, val);
        nw.cnt = nodes[nw.lc].cnt + nodes[nw.rc].cnt;
        nw.sum = nodes[nw.lc].sum + nodes[nw.rc].sum;
        return newNode(nw);
    }

    int update(int ver, int pos, int val) {
        int newRoot = update(root[ver], 1, n, pos, val);
        root.push_back(newRoot);
        return SZ(root) - 1;
    }

    ll query(int id1, int id2, int l, int r, int k) {
        if (k == 0) return 0;
        int cnt = nodes[id2].cnt - nodes[id1].cnt;
        ll sum = nodes[id2].sum - nodes[id1].sum;
        if (k >= cnt) return sum;
        if (l == r) return (sum / cnt) * k;
        int mid = (l + r) >> 1;
        int rc1 = nodes[id1].rc, rc2 = nodes[id2].rc;
        int rcnt = nodes[rc2].cnt - nodes[rc1].cnt;

        if (k <= rcnt) return query(rc1, rc2, mid + 1, r, k);
        ll rsum = nodes[rc2].sum - nodes[rc1].sum;
        return rsum + query(nodes[id1].lc, nodes[id2].lc, l, mid, k - rcnt);
    }

    ll query(int l, int r, int k) {
        return query(root[l - 1], root[r], 1, n, k);
    }
};