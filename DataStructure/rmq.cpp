// 1-indexed
template<typename T, T (*op)(T, T)>
struct SparseTable {
    int n;
    vector<vector<int>> spt;

    SparseTable() = default;
    template<typename A>
    SparseTable(int _n, const A &a) {init(_n, a);}

    template<typename A>
    void init(int _n, const A &a) {
        n = _n; int LG = __lg(n);
        spt.assign(LG + 1, vector<T>(n + 1));
        for (int i = 1; i <= n; ++i)
            spt[0][i] = a[i];
        for (int j = 1; j <= LG; ++j)
            for (int i = 1; i + (1 << j) - 1 <= n; ++i) 
                spt[j][i] = op(spt[j - 1][i], spt[j - 1][i + (1 << (j - 1))]);
    }

    T query(int l, int r) {
        int k = __lg(r - l + 1);
        return op(spt[k][l], spt[k][r - (1 << k) + 1]);
    }
};

template<class T> T _min(T a, T b) {return (a > b ? b : a);}
template<class T> T _max(T a, T b) {return (a > b ? a : b);}
// Example Usage: SparseTable<int, _min> spt(n, a);