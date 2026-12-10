// Sliding window for any associative operator
template<typename T, T (*op)(T, T)>
struct TwoStack {
    vector<pair<T, T>> stk1, stk2;
    TwoStack() = default;

    void push(T x) {
        T nw = stk1.empty() ? x : op(stk1.back().se, x);
        stk1.push_back({x, nw});
    }

    void pop() {
        assert(!empty());

        if (stk2.empty()) {
            while (!stk1.empty()) {
                T x = stk1.back().fi;
                stk1.pop_back();
                T nw = stk2.empty() ? x : op(x, stk2.back().se);
                stk2.push_back({x, nw});
            }
        }

        stk2.pop_back();
    }

    T query() {
        assert(!empty());
        if (stk1.empty()) return stk2.back().se;
        if (stk2.empty()) return stk1.back().se;
        return op(stk2.back().se, stk1.back().se);
    }

    bool empty() {return stk1.empty() && stk2.empty();}
    int size() {return stk1.size() + stk2.size();}
    void clear() {
        stk1.clear();
        stk2.clear();
    }
};

template<class T> T _or(T a, T b) {return (a | b);}
template<class T> T _gcd(T a, T b) {return __gcd(a, b);}
// Example Usage: TwoStack<int, _or> ds;