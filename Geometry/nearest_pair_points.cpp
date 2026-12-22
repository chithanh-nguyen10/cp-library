// Returns squared distance of the closest pair, -1 if n < 2
// Time complexity: O(n log n)
ll closestPair(vector<pii> p) {
    int n = SZ(p);
    if (n < 2) return -1;
    sort(all(p));
    ll ans = LLONG_MAX;
    set<pll> st;
    int l = 0;

    for (int i = 0; i < n; ++i) {
        while (l < i) {
            ll x = (ll)p[i].fi - p[l].fi;
            if (x * x < ans) break;
            st.erase({p[l].se, p[l].fi});
            ++l;
        }

        ll d = sqrtl(ans) + 1;
        auto it = st.lower_bound({p[i].se - d, LLONG_MIN});
        while (it != st.end() && it->fi <= p[i].se + d) {
            ll x = (ll)p[i].fi - it->se;
            ll y = (ll)p[i].se - it->fi;
            minimize(ans, x * x + y * y);
            ++it;
        }
        if (ans == 0) return 0;
        st.insert({p[i].se, p[i].fi});
    }

    return ans;
}