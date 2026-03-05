#include <iostream>
#include <cstdio>
#include <algorithm>
#include <cstring>
#include <string>
#include <stack>
#include <queue>
#include <set>
#include <map>
#include <unordered_map>
#include <vector>
#include <cassert>
#include <cstdlib>
#include <iomanip>
#define fi first
#define se second
// #define int ll
#define rep(i, l, r) for (int i = (l); i <= (r); ++i)
#define per(i, r, l) for (int i = (r); i >= (l); --i)
using namespace std;
typedef long long ll;
typedef long double ldouble;

constexpr int inf_int = 0x3f3f3f3f;
constexpr ll inf_ll = 0x3f3f3f3f3f3f3f3fLL;

constexpr int maxn = 1000010;

int n, q;
int a[maxn];
int p[maxn];
struct Edge {
	int u, v, nxt;
} edges[maxn];
int cnt_edge = 1, head[maxn];
inline void add(int u, int v) {
	edges[++cnt_edge] = { u, v, head[u] };
	head[u] = cnt_edge;
}

int sz[maxn];
void dfs(int u, int fa = 0) {
	sz[u] = 1;
	for (int vw = head[u]; vw; vw = edges[vw].nxt) {
		const int v = edges[vw].v;
		if (fa == v) continue;
		dfs(v, u);
		sz[u] += sz[v];
	}
}

int bn;
int op_a, op_b, mn;
bool del[maxn];
void dfs2(int u, int fa) {
	if (fa != bn) {
		if (abs(a[u] - a[fa]) < mn) {
			mn = abs(a[u] - a[fa]);
			// assert(mn != 0);
			op_a = fa, op_b = u;
		} else if (abs(a[u] - a[fa]) == mn && min(a[u], a[fa]) > min(a[op_a], a[op_b])) {
			mn = abs(a[u] - a[fa]);
			// assert(mn != 0);
			op_a = fa, op_b = u;
		}
	}
	for (int vw = head[u]; vw; vw = edges[vw].nxt) {
		const int v = edges[vw].v;
		if (fa == v || del[v]) continue;
		dfs2(v, u);
	}
}

int main() {
	ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
	freopen("tree.in", "r", stdin); freopen("tree.out", "w", stdout);
	// freopen("ex_tree1.in", "r", stdin); freopen("ex_tree1.my", "w", stdout);

	cin >> n;
	rep(i, 1, n) cin >> a[i];
	rep(i, 2, n) {
		cin >> p[i];
		add(p[i], i);
		add(i, p[i]);
	}

	dfs(1);

	cin >> q;
	rep(idq, 1, q) {
		int opt; cin >> opt;
		if (opt == 1) {
			int x, y; cin >> x >> y;
		} else {
			int x; cin >> x;
			int bn = p[x];
			ll ans = 0LL;
			rep(cnt, 1, sz[x] - 1) {
				mn = inf_int;
				dfs2(x, p[x]);
				for (int vw = head[op_b]; vw; vw = edges[vw].nxt) {
					const int v = edges[vw].v;
					if (v == op_a) continue;
					add(op_a, v);
					add(v, op_a);
				}
				a[op_a] = min(a[op_a], a[op_b]);
				del[op_b] = true;
				ans += mn;
			}
			cout << ans << "\n";
		}
	}

	return 0;
}
