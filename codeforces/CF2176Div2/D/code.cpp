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

constexpr ll mod = 998244353LL;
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

// constexpr int maxn =

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int T; cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        vector<ll> a(n + 1, 0);
        rep(i, 1, n) cin >> a[i];
        vector<vector<int>> V(n + 1, vector<int>());
        vector<vector<int>> _V(n + 1, vector<int>());
        rep(i, 1, m) {
            int u, v;
            cin >> u >> v;
            V[u].push_back(v);
            _V[v].push_back(u);
        }

        ll ans = 0LL;

        vector<map<ll, ll>> dp(n + 1, map<ll, ll>());

        vector<int> ids(n);
        rep(i, 1, n) ids[i - 1] = i;
        sort(ids.begin(), ids.end(), [&](int i, int j) { return a[i] > a[j]; });

        for (int scd : ids) {
            for (int fst : _V[scd]) {
                if (scd == fst)
                    continue;

                const ll fst_val = a[fst];
                const ll scd_val = a[scd];
                const ll thd_val = a[fst] + a[scd];

                const ll cont = 1LL + dp[scd][thd_val];
                dp[fst][scd_val] = (dp[fst][scd_val] + cont) % mod;
                ans = (ans + cont) % mod;
            }
        }

        cout << (ans % mod + mod) % mod << '\n';
    }

    return 0;
}