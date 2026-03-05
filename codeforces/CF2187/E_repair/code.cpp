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
#include <queue>
using namespace std;
typedef long long ll;
#define int ll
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

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int T; cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        vector<int> fa(n + 1, 0);
        rep(i, 1, n - 1)
            fa[i] = i + 1;
        rep(i, 1, m) {
            int u, v;
            cin >> u >> v;
            fa[u] = max(fa[u], v);
        }
        vector<vector<int>> V(n + 1);
        rep(i, 1, n)
            V[fa[i]].push_back(i);

        vector<int> sb(n + 1, 0), e(n + 2, 0), d(n + 1, 0);
        function<void(int)> construct = [&](int u) -> void {
            sb[u] = 1;
            d[u] = d[fa[u]] + 1;
            for (int v : V[u]) {
                construct(v);
                sb[u] += sb[v];
            }
        };

        d[0] = 0;
        construct(n);
        rep(i, 1, n)
            ++e[d[i]];
        per(i, n, 1)
            e[i] += e[i + 1];

        ll ans = 0LL;

        rep(u, 1, n) {
            const ll cont = (ll)d[u] * e[d[u] + 1];
            ans += cont;
        }

        rep(u, 1, n) {
            ll cont = -(ll)d[u] * (sb[u] * ll(sb[u] - 1LL)) / 2LL;
            for (int v : V[u])
                cont += (ll)d[u] * (sb[v] * ll(sb[v] - 1LL)) / 2LL;
            ans += cont;
        }

        vector<int> c(n + 1, 0);
        rep(i, 1, n)
            ++c[d[i]];

        rep(d, 1, n) {
            const ll cont = (ll)c[d] * (c[d] - 1) * d;
            ans += cont;
        }

        vector<map<int, int>*> cnt(n + 1);
        vector<vector<int>*> S(n + 1);
        function<void(int)> dfs = [&](int u) -> void {
            int biggest = -1;
            for (int v : V[u]) {
                dfs(v);
                if (biggest == -1 || sb[v] > sb[biggest])
                    biggest = v;
            }

            if (biggest == -1) {
                cnt[u] = new map<int, int>;
                (*cnt[u])[d[u]] = 1;
                S[u] = new vector<int>;
                S[u]->push_back(u);
                return;
            }

            cnt[u] = cnt[biggest];
            S[u] = S[biggest];

            ll cont = 0LL;

            for (int v : V[u]) {
                if (v == biggest)
                    continue;
                for (int y : *S[v]) {
                    cont += -(ll)d[u] * (*cnt[u])[d[y]];
                }
                for (int y : *S[v]) {
                    (*cnt[u])[d[y]] += 1;
                    S[u]->push_back(y);
                }
            }

            assert((*cnt[u])[d[u]] == 0);
            (*cnt[u])[d[u]] = 1;
            S[u]->push_back(u);

            ans += cont;
        };

        auto lca = [&](int a, int b) {
            if (d[a] > d[b])
                swap(a, b);
            while (d[b] > d[a])
                b = fa[b];
            while (a != b)
                a = fa[a], b = fa[b];
            return a;
        };

        dfs(n);
        // rep(u, 1, n) {
        //     ll cont = 0LL;
        //     rep(a, 1, n) {
        //         rep(b, a + 1, n) {
        //             if (d[a] == d[b] && lca(a, b) == u)
        //                 cont -= (ll)d[u];
        //         }
        //     }
        //     ans += cont;
        // }
        rep(i, 1, n)
            assert((*cnt[n])[i] == c[i]);

        cout << ans << '\n';
    }

    return 0;
}