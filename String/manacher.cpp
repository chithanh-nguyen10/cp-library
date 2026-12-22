// 0-indexed
// Returns 2n - 1 palindrome lengths.
// z[2 * i]: longest odd palindrome centered at s[i].
// z[2 * i + 1]: longest even palindrome centered between s[i] and s[i + 1].
// s[l..r] is a palindrome iff z[l + r] >= r - l + 1.
// Input string must not contain '$', '#', '&'.
// Time: O(n)
vector<int> manacher(string _s) {
    if (_s.empty()) return {};
    string s = "$";
    for (char c : _s) s += c, s += '#';
    s.back() = '&';
    int n = SZ(s);
    vector<int> z(n, 1);
    for (int i = 1, l = 0, r = 0; i < n - 1; ++i) {
        if (i < r) z[i] = min(r - i, z[l + r - i - 1]);
        while (s[i - z[i]] == s[i + z[i]]) ++z[i];
        if (i + z[i] > r) l = i - z[i] + 1, r = i + z[i];
        z[i] = (z[i] - (i & 1)) / 2 * 2 + (i & 1);
    }
    return vector<int>(z.begin() + 1, z.end() - 1);
}