ll floor_div(ll a, ll b) {
    if (b < 0) a = -a, b = -b;
    return a / b - (a < 0 && a % b);
}
ll ceil_div(ll a, ll b) {
    if (b < 0) a = -a, b = -b;
    return a / b + (a > 0 && a % b);
}
ll extgcd(ll a, ll b, ll &x, ll &y) {
    if (!b) return x = 1, y = 0, a;
    ll g = extgcd(b, a % b, y, x);
    y -= a / b * x;
    return g;
}
 
ll countDiophantine(ll a, ll b, ll c, ll Lx, ll Rx, ll Ly, ll Ry) {
    if (Lx > Rx || Ly > Ry) return 0ll;
    if (a == 0 && b == 0) {
        if (c == 0) return (Rx - Lx + 1) * (Ry - Ly + 1);
        return 0;
    }
 
    if (a == 0) {
        // by = c
        if (c % b != 0) return 0;
        ll y = c / b;
        if (Ly <= y && y <= Ry) return Rx - Lx + 1;
        return 0;
    }
 
    if (b == 0) {
        // ax = c;
        if (c % a != 0) return 0;
        ll x = c / a;
        if (Lx <= x && x <= Rx) return Ry - Ly + 1;
        return 0;
    } 
 
    ll x0 = 0, y0 = 0;
    ll g = extgcd(abs(a), abs(b), x0, y0);
    if (c % g != 0) return 0;
    ll mul = c / g; x0 *= mul; y0 *= mul;
    if (a < 0) x0 = -x0;
    if (b < 0) y0 = -y0;
    ll dx = b / g, dy = -a / g;
    // x = x0 + dx * t
    // y = y0 + dy * t
    ll tx_min, tx_max, ty_min, ty_max;
    if (dx > 0) {
        tx_min = ceil_div(Lx - x0, dx);
        tx_max = floor_div(Rx - x0, dx);
    } else {
        tx_min = ceil_div(Rx - x0, dx);
        tx_max = floor_div(Lx - x0, dx);
    }
 
    if (dy > 0) {
        ty_min = ceil_div(Ly - y0, dy);
        ty_max = floor_div(Ry - y0, dy);
    } else {
        ty_min = ceil_div(Ry - y0, dy);
        ty_max = floor_div(Ly - y0, dy);
    }
 
    ll L = max(tx_min, ty_min), R = min(tx_max, ty_max);
    return max(0ll, R - L + 1);
}