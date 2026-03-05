// #include <bits/stdc++.h>
#include <algorithm>
#include <cstring>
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
// #define mp make_pair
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
        vector<int> a(n + 10, 0);
        rep(i, 1, n - 1)
            a[i] = i + 1;
        rep(i, 1, m) {
            int u, v;
            cin >> u >> v;
            a[u] = max(a[u], v);
        }

        vector<vector<int>> V(n + 10, vector<int>());
        rep(i, 1, n - 1)
            V[a[i]].push_back(i);

        ll ans = 0LL;

        vector<int> d(n + 10, 0), e(n + 10, 0), s(n + 10, 0);
        function<void(const int)> construct = [&](const int u) -> void {
            s[u] = 1;
            e[d[u]] += 1;
            for (int v : V[u]) {
                d[v] = d[u] + 1;
                construct(v);
                s[u] += s[v];
            }
        };

        d[n] = 1;
        construct(n);
        per(i, n, 1)
            e[i] += e[i + 1];

        vector<int> ds(n + 10, 0);
        rep(i, 1, n)
            ds[i] = d[i];
        sort(ds.begin() + 1, ds.begin() + n + 1);
        rep(i, 1, n) {
            ans += (ll)ds[i] * (n - i);
        }

        rep(u, 1, n) {
            // const ll cont_a = (ll)d[u] * e[d[u] + 1];
            const ll cont_a = 0LL;

            ll cont_b = -(ll)d[u] * (s[u] - 1) * s[u];
            for (int v : V[u])
                cont_b += (ll)d[u] * (s[v] - 1) * s[v];
            assert(cont_b % 2 == 0);
            cont_b /= 2LL;

            const ll cont = cont_a + cont_b;
            ans += cont;
        }

        vector<map<int, int>*> cnt(n + 10);
        vector<vector<int>*> T(n + 10);
        function<void(const int)> dfs = [&](const int u) -> void {
            int big_child = -1;
            for (int v : V[u]) {
                if (big_child == -1 || s[v] > s[big_child])
                    big_child = v;
                dfs(v);
            }

            if (big_child == -1) {
                cnt[u] = new map<int, int>;
                (*cnt[u])[d[u]] = 1;
                T[u] = new vector<int>(1, u);
                return;
            }

            cnt[u] = cnt[big_child];
            T[u] = T[big_child];
            T[u]->push_back(u);
            (*cnt[u])[d[u]] += 1;

            ll cont = 0LL;
            for (int v : V[u]) {
                if (v != big_child) {
                    for (int y : *T[v]) {
                        cont += ll(d[y] - d[u]) * (*cnt[u])[d[y]];
                        (*cnt[u])[d[y]] += 1;
                        T[u]->push_back(y);
                    }
                }
            }

            ans += cont;
        };

        dfs(n);

        cout << ans << '\n';
    }

    return 0;
}









