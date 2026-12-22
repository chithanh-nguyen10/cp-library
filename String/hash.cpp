// 1-indexed string, get(l, r) is inclusive.
// Build: O(n), query/pop_back: O(1), push_back: amortized O(1).
struct Hash {
    const int X1 = 911382323, X2 = 972663749;
    const int P1 = 1000000021, P2 = 1000000033;

    string s;
    int n;
    vector<ll> hsh1, hsh2, power1, power2;

    Hash(int n, string s) : s(s), n(n), hsh1(n + 1), hsh2(n + 1), power1(n + 1), power2(n + 1) {
        power1[0] = power2[0] = 1;
        for (int i = 1; i <= n; ++i) {
            int c = (unsigned char)s[i] + 1;
            hsh1[i] = (hsh1[i - 1] * X1 + c) % P1;
            hsh2[i] = (hsh2[i - 1] * X2 + c) % P2;
            power1[i] = power1[i - 1] * X1 % P1;
            power2[i] = power2[i - 1] * X2 % P2;
        }
    }

    void push_back(char ch) {
        int c = (unsigned char)ch + 1;
        s.push_back(ch);
        ++n;
        hsh1.push_back((hsh1.back() * X1 + c) % P1);
        hsh2.push_back((hsh2.back() * X2 + c) % P2);
        power1.push_back(power1.back() * X1 % P1);
        power2.push_back(power2.back() * X2 % P2);
    }

    void pop_back() {
        assert(n > 0);
        s.pop_back();
        --n;
        hsh1.pop_back();
        hsh2.pop_back();
        power1.pop_back();
        power2.pop_back();
    }

    array<ll, 2> get(int l, int r) {
        if (l > r) return {0, 0};
        int len = r - l + 1;
        ll h1 = (hsh1[r] - hsh1[l - 1] * power1[len] % P1 + P1) % P1;
        ll h2 = (hsh2[r] - hsh2[l - 1] * power2[len] % P2 + P2) % P2;
        return {h1, h2};
    }

    array<ll, 2> get() {
        return {hsh1[n], hsh2[n]};
    }
};