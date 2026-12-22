pll check(ll penalty) {
    // Returns {cost, cnt}, where cnt is the number of chosen items
    // Minimize: add penalty per item, and minimize cnt on ties
    // Maximize: subtract penalty per item, and maximize cnt on ties
}

void solve() {
    bool minimize = 0;
    // range ans [L, R], binary search on range [-(R - L), R - L]
    int l = 0, r = (ll)1e18, opt = -1;
    while (l <= r) {
        ll mid = (l + r) >> 1;
        pll cur = check(mid);
        if (minimize ? cur.se <= k : cur.se >= k) {
            opt = mid;
            if (minimize) r = mid - 1;
            else l = mid + 1;
        } else {
            if (minimize) l = mid + 1;
            else r = mid - 1;
        }
    }

    if (opt == -1) {
        // No way to choose exactly k items; may be unnecessary for some problems
    }

    pll info = check(opt);
    ll ans = info.fi + (minimize ? -1 : 1) * opt * k;
}