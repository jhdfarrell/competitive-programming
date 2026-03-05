// #include <bits/stdc++.h>
#include <iostream>
#include <algorithm>
#include <cstring>
#include <string>
#include <cstdlib>
#include <cassert>
#include <set>
#include <queue>
#include <stack>
#include <map>
#include <unordered_map>
#include <functional>
#include <vector>
using namespace std;
typedef long long ll;

constexpr int inf_int = 0x3f3f3f3f;
constexpr ll inf_ll = 0x3f3f3f3f3f3f3f3fLL;

#define fi first
#define se second
#define rep(i, l, r) for (int i = (l); i <= (r); ++i)
#define per(i, r, l) for (int i = (r); i >= (l); --i)

constexpr int maxn = 200010 * 2, maxm = 200010 * 2;

int n, m;

struct Edge {
    bool disabled;
    int u, v, w, nxt;
} edges[maxm * 2];
int cnt_edge = 1, head[maxn];
void clear_map() {
    cnt_edge = 1;
    rep(i, 1, n)
        head[i] = 0;
}
inline void add(int u, int v, int w) {
    edges[++cnt_edge] = { false, u, v, w, head[u] };
    head[u] = cnt_edge;
}

int main() {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);

    int T;
    cin >> T;
    while (T--) {
        cin >> n >> m;
        clear_map();
        rep(i, 1, m) {
            int u, v, w;
            string s;
            cin >> u >> v >> s;
            w = s[0] - 'a' + 1;
            add(u, v, w);
            add(v, u, w);
        }

        if (n == 1 && m == 0) {
            cout << "0\n";
            continue;
        }

        vector<int> ans(n + 1, -1);

        vector<int> cur;
        cur.push_back(1);
        ans[1] = 0;
        for (int d = 1; d <= n; ++d) {
            vector<int> pot;

            int min_w = inf_int;
            for (int u : cur) {
                for (int vw = head[u]; vw; vw = edges[vw].nxt) {
                    const int v = edges[vw].v, w = edges[vw].w;
                    min_w = min(min_w, w);
                }
            }

            for (int u : cur) {
                for (int vw = head[u]; vw; vw = edges[vw].nxt) {
                    const int v = edges[vw].v, w = edges[vw].w;
                    if (w != min_w)
                        continue;
                    pot.push_back(v);
                }
            }

            cur.clear();
            for (int x : pot) {
                if (ans[x] == -1) {
                    ans[x] = d;
                    cur.push_back(x);
                }
            }
        }

        rep(i, 1, n - 1)
            cout << ans[i] << ' ';
        cout << ans[n] << '\n';
    }

    return 0;
}

