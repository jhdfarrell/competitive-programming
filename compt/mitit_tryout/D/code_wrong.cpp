// #include <bits/stdc++.h>
#include <algorithm>
#include <iostream>
#include <iomanip>
#include <set>
#include <map>
#include <unordered_map>
#include <cstdio>
#include <vector>
#include <functional>
#include <cstdlib>
#include <cmath>
#include <cassert>
#include <stack>
#include <cstring>
#include <vector>
#include <queue>
using namespace std;
typedef long long ll;
// #define int ll
#define mp make_pair
#define pb push_back
#define eb emplace_back
#define fi first
#define se second
#define rep(i, l, r) for (int (i) = (l); (i) <= (r); ++(i))
#define per(i, r, l) for (int (i) = (r); (i) >= (l); --(i))

constexpr int inf_int = 0x3fffffff;
constexpr ll inf_ll = 0x3fffffffffffffffLL;

constexpr int mod = 1000000007;
int fstpow(int base, int exp) {
    int rtn = 1;
    while (exp) {
        if (exp & 1)
            rtn = (ll)rtn * base % mod;
        base = (ll)base * base % mod, exp >>= 1;
    }
    return rtn;
}
int rev(int n) {
    return fstpow(n, mod - 2);
}
int supermod(int x) {
    return (x >= mod ? x % mod : x < 0 ? x % mod + mod : x);
}
// ll supermod(ll x) {
//     return (x >= mod ? x % mod : x < 0LL ? x % mod + mod : x);
// }

constexpr int maxn = 200010 * 5, maxm = 200010 * 2 * 5;

struct Edge {
    int u, v, w;
} edges[maxm];
int cnt_edge = 0;

int n, m;

int color[maxn];
int fst[maxn], scd[maxn];

int fa[maxn], sz[maxn];
vector<int> V[maxn], S[maxn];
int find(int x) {
    return fa[x] == x ? x : find(fa[x]);
}

int flip1(int x, int& cnt, int lim = 0) {
    if (lim == 0)
        color[x] = 3 - color[x];
    cnt += 1;
    if (lim)
        assert(cnt <= lim);
    for (int v : V[x]) {
        flip1(v, cnt, lim);
    }
    return cnt;
}

int flip2(int x, bool real = true) {
    int cnt = 0;
    for (int y : S[x]) {
        if (real)
            color[y] = 3 - color[y];
        ++cnt;
    }
    return cnt;
}

bool check(int fx) {
    int lim = flip2(fx, false);
    int cnt = 0;
    bool ck = flip1(fx, cnt, lim);
    return ck;
}

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    cin >> n >> m;
    rep(i, 1, m) {
        int u, v, w;
        cin >> u >> v >> w;
        edges[++cnt_edge] = { u, v, w };
    }

    sort(edges + 1, edges + m + 1, [](auto& a, auto& b) { return a.w < b.w; });

    memset(fst, 0x3f, sizeof(fst));
    memset(scd, 0x3f, sizeof(scd));
    int cur = inf_int, ans = 0LL;

    auto upd = [&](const int u, const int w) {
        if (w <= fst[u]) {
            scd[u] = fst[u];
            fst[u] = w;
        } else if (w <= scd[u]) {
            scd[u] = w;
        }
    };

    auto upd_cur = [&](const int u) {
        const int cont_u = fst[u] + scd[u];
        if (cont_u < cur)
            cur = cont_u;
    };

    rep(i, 1, n)
        fa[i] = i, sz[i] = 1, S[i].push_back(i);

    edges[++cnt_edge] = { 0, 0, inf_int };
    for (int i = 1; i <= cnt_edge; ++i) {
        ans = max(ans, min(edges[i].w, cur));

        if (i <= m) {
            const int u = edges[i].u, v = edges[i].v, w = edges[i].w;

            const int fu = find(u), fv = find(v);
            if (!color[u] && !color[v]) {
                color[u] = 1, color[v] = 2;
            } else if (color[u] && !color[v]) {
                color[v] = 3 - color[u];
            } else if (color[v] && !color[u]) {
                color[u] = 3 - color[v];
            } else if (color[u] == color[v]) {
                if (fu == fv)
                    break;
                else if (sz[u] <= sz[v]) {
                    bool ck = check(fu);
                    assert(ck);
                    flip2(fu);
                } else {
                    bool ck = check(fv);
                    assert(ck);
                    flip2(fv);
                }
            }
            if (fu != fv) {
                if (sz[fu] <= sz[fv]) {
                    fa[fu] = fv, sz[fv] += sz[fu], V[fv].push_back(fu);
                    for (int x : S[fu])
                        S[fv].push_back(x);
                    S[fu].clear();
                } else {
                    fa[fv] = fu, sz[fu] += sz[fv], V[fu].push_back(fv);
                    for (int x : S[fv])
                        S[fu].push_back(x);
                    S[fv].clear();
                }
            }

            upd(u, w);
            upd(v, w);
            upd_cur(u);
            upd_cur(v);
        }
    }

    cout << ans << '\n';

    return 0;
}