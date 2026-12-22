struct Tag {
    int val = -1; // none
    bool flip = 0;
 
    Tag(int v = -1, bool f = 0) : val(v), flip(f) {
        if (val != -1 && flip) assert(0);
    }
 
    void apply(const Tag &other) {
        if (other.flip) {
            if (val != -1) val ^= 1;
            else flip ^= 1;
        } else if (other.val != -1) {
            val = other.val;
            flip = 0;
        }
    }
};
 
struct Info {
    ll sum = 0, len = 0;
    Info() {} 
    void makeDefault(ll l, ll r) {sum = 0; len = r - l + 1;}
    Info operator + (const Info &other) const {
        Info res;
        res.sum = sum + other.sum;
        res.len = len + other.len;
        return res;
    }
 
    void apply(const Tag &t) {
        if (t.flip) sum = len - sum;
        else if (t.val != -1) sum = t.val * len;
    }
};
 
struct DynamicSegmentTree {
    const ll LIM = (ll)1e18 + 1;
    struct Node {
        Info info;
        Tag lazy;
        int lc = 0, rc = 0;  
    };
 
    vector<Node> nodes;
    DynamicSegmentTree() : nodes(2) {}
 
    void apply(int id, const Tag &t) {
        nodes[id].info.apply(t);
        nodes[id].lazy.apply(t);
    }
 
    void push(int id) {
        apply(nodes[id].lc, nodes[id].lazy);
        apply(nodes[id].rc, nodes[id].lazy);
        nodes[id].lazy = Tag();
    }
 
    void newNode(int &id, ll l, ll r) {
        id = SZ(nodes);
        nodes.push_back(nodes[0]);
        nodes.back().info.makeDefault(l, r);
    }
    
    void update(int id, ll l, ll r, ll u, ll v, const Tag &t) {
        if (v < l || r < u) return;
        if (u <= l && r <= v) return apply(id, t), void();
        ll mid = (l + r) >> 1ll;
        if (nodes[id].lc == 0) newNode(nodes[id].lc, l, mid);
        if (nodes[id].rc == 0) newNode(nodes[id].rc, mid + 1, r);
        push(id);
        update(nodes[id].lc, l, mid, u, v, t);
        update(nodes[id].rc, mid + 1, r, u, v, t);
        nodes[id].info = nodes[nodes[id].lc].info + nodes[nodes[id].rc].info;
    }
 
    void update(ll u, ll v, const Tag &t) {
        update(1, 1, LIM, u, v, t);
    }
    
    ll query(int id, ll l, ll r) {
        if (nodes[id].info.sum == 0) return l;
        ll mid = (l + r) >> 1ll;
        if (nodes[id].lc == 0) newNode(nodes[id].lc, l, mid);
        if (nodes[id].rc == 0) newNode(nodes[id].rc, mid + 1, r);
        push(id);
        if (nodes[nodes[id].lc].info.sum == nodes[nodes[id].lc].info.len)
            return query(nodes[id].rc, mid + 1, r);
        return query(nodes[id].lc, l, mid);
    }
 
    ll query() {return query(1, 1, LIM);}
};