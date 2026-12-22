// 1-indexed string, lowercase 'a' - 'z'
// pi[i]: longest proper prefix of s[1..i] which is also a suffix
// aut[i][c]: next matched prefix length after appending char('a' + c)
// Time complexity: O(26 * n)

const int MAXN = (int)2e5 + 5;
int n, pi[MAXN], aut[MAXN][26];
string s;

void init() {
    cin >> s;
    n = SZ(s); s = ' ' + s;

    for (int i = 2; i <= n; ++i) {
        int j = pi[i - 1];
        while (j > 0 && s[j + 1] != s[i]) j = pi[j];
        pi[i] = j + (s[j + 1] == s[i]);
    }

    for (int i = 0; i <= n; ++i) {
        for (int c = 0; c < 26; ++c) {
            if (i < n && s[i + 1] == c + 'a') aut[i][c] = i + 1;
            else if (i == 0) aut[i][c] = 0;
            else aut[i][c] = aut[pi[i]][c];
        }
    }
}