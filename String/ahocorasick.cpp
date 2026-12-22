struct AhoCorasick {
	struct Node {
		int p, c;
		int end = 0, cnt = 0;
		int link = 0, out = 0;
		array<int, 26> go = {};
 
		Node(int p = -1, int c = -1) : p(p), c(c) {}
	};
 
	vector<Node> trie;
	vector<int> q;
 
	AhoCorasick() : trie(1) {}
 
	int add(string s) {
		int u = 0;
		for (char ch : s) {
			int c = ch - 'a';
			if (!trie[u].go[c]) {
				trie[u].go[c] = trie.size();
				trie.emplace_back(u, c);
			}
			u = trie[u].go[c];
		}
		trie[u].end++;
		return u;
	}
 
	void add(vector<string> ss) {
		for (string s : ss)
			add(s);
	}
 
	void build() {
		int n = trie.size();
		q.resize(n);
		int cur = 0; q[cur++] = 0;
 
		for (int i = 0; i < n; ++i) {
			int u = q[i];
			if (u) {
				trie[u].link = trie[u].p == 0 ? 0 :
					trie[trie[trie[u].p].link].go[trie[u].c];
				int v = trie[u].link;
				trie[u].out = trie[v].end ? v : trie[v].out;
				trie[u].cnt = trie[u].end + trie[v].cnt;
			} else trie[u].cnt = trie[u].end;
 
			for (int c = 0; c < 26; ++c) {
				if (trie[u].go[c])
					q[cur++] = trie[u].go[c];
				else
					trie[u].go[c] = u == 0 ? 0 : trie[trie[u].link].go[c];
			}
		}
	}
 
    ll query(string &s) {
        ll ans = 0;
        int cur = 0;
        for (char c : s) {
            cur = go(cur, c);
            ans += cnt(cur);
        }
        return ans;
    }
 
	int size() { return trie.size(); }
	int link(int u) { return trie[u].link; }
	int out(int u) { return trie[u].out; }
	int go(int u, char c) { return trie[u].go[c - 'a']; }
	int end(int u) { return trie[u].end; }
	int cnt(int u) { return trie[u].cnt; }
};
 
/*
link corresponds to the longest proper suffix that exists in the trie.
out corresponds to the nearest terminal suffix.
go(u, c) extends the current state by the next character.
end[u] is the number of strings ending exactly at node u.
cnt[u] is the number of strings ending at u or along its suffix-link chain.
 
Example: AC = {"a", "ba", "cba"}
link["cba"] = "ba"
out["cba"] = "ba"
go("cb", 'a') = "cba"
end["cba"] = 1
cnt["cba"] = 3
*/
 
struct AhoCorasickContainer {
	vector<vector<string>> sss;
	vector<AhoCorasick> ahos;
	int status;
 
	AhoCorasickContainer(int LOG) : sss(LOG), ahos(LOG), status(0) {}
 
	void add(vector<string> ss, int i) {
		if (status >> i & 1) {
			ss.reserve(ss.size() + sss[i].size());
			ss.insert(ss.end(), sss[i].begin(), sss[i].end());
			sss[i].clear();
			ahos[i] = AhoCorasick();
			status ^= 1 << i;
			add(ss, i + 1);
		} else {
			ahos[i].add(ss);
			ahos[i].build();
			sss[i] = ss;
			status ^= 1 << i;
		}
	}
 
	void add(string s) {
		add({s}, 0);
	}
 
    ll query(string &s) {
        ll ans = 0;
        for (int i = 0; i < SZ(ahos); ++i)
            if (BIT(status, i)) ans += ahos[i].query(s);
        return ans;
    }
};