/*
Author: Nguyen Chi Thanh - High School for the Gifted - VNU.HCM (i2528)
*/
#include <bits/stdc++.h>
using namespace std;

/* START OF TEMPALTE */

// #define int long long
#define ll long long
#define ull unsigned long long
#define ld long double
#define pii pair<int, int>
#define pll pair<ll, ll>
#define fi first
#define se second
#define popcount __builtin_popcountll
#define all(x) (x).begin(), (x).end()
#define BIT(x, i) (((x) >> (i)) & 1)
#define MASK(x) (1ll << (x))
#define SZ(a) ((int32_t)a.size())

#define debug(a, l, r) {for (int _i = (l); _i <= (r); ++_i) cout << (a)[_i] << ' '; cout << '\n';}

template<class X, class Y>
bool minimize(X &x, const Y &y) {
    if (x > y) {
        x = y;
        return true;
    } else return false;
}

template<class X, class Y>
bool maximize(X &x, const Y &y) {
    if (x < y) {
        x = y;
        return true;
    } else return false;
}

/* END OF TEMPALTE */

signed main() {
    const int NTEST = 100;
    for (int test = 1; test <= NTEST; ++test) {
        system("GIFT_gen.exe");
        system("GIFT_brute.exe");
        auto st = chrono::steady_clock::now();
        system("GIFT.exe");
        auto en = chrono::steady_clock::now();

        if (system("fc GIFT.OUT GIFT.ANS") != 0) {
            cerr << "WA on test #" << test << '\n';
            exit(0);
        }

        cerr << "AC on test #" << test << '\n';
        double rt = chrono::duration<double>(en - st).count();
        cerr << "Runtime: " << rt << '\n';
    }


    return 0;
}