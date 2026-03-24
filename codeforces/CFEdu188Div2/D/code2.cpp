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
// #define int ll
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
ll supermod(ll x) {
    return (x >= mod ? x % mod : x < 0LL ? x % mod + mod : x);
}

constexpr int maxn = 200010 * 2, maxm = 200010 * 4;

int n, m;
vector<int> V[maxn];

int cnt[3] = {};
int vis[maxn];
bool dfs(int u) {
    assert(vis[u]);
    cnt[vis[u]] += 1;
    for (int v : V[u]) {
        if (vis[v]) {
            if (vis[v] == vis[u]) {
                return false;
            } else {
                continue;
            }
        } else {
            vis[v] = 3 - vis[u];
            if (!dfs(v))
                return false;
        }
    }
    return true;
}

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int T; cin >> T;
    while (T--) {
        cin >> n >> m;
        for (int i = 1; i <= n; ++i)
            vis[i] = 0, V[i].clear();
        for (int i = 1, u, v; i <= m; ++i) {
            cin >> u >> v;
            V[u].push_back(v);
            V[v].push_back(u);
        }

        int ans = 0;

        for (int i = 1; i <= n; ++i) {
            if (vis[i])
                continue;
            cnt[1] = cnt[2] = 0;
            vis[i] = 1;
            const bool bi = dfs(i);
            if (bi) {
                ans += max(cnt[1], cnt[2]);
            }
        }

        cout << ans << "\n";
    }

    return 0;
}