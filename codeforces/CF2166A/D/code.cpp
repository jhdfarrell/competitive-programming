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

constexpr int mod = 998244353;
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

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int T; cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<int> a(n + 1, 0);
        rep(i, 1, n) cin >> a[i];
        sort(a.begin() + 1, a.end());

        int lst = 0;
        vector<pair<int, int>> b(1, mp(0, 0));
        rep(i, 1, n) {
            if (a[i] == lst) {
                b.back().se += 1;
            } else {
                b.eb(a[i], 1);
                lst = a[i];
            }
        }
        const int m = b.size() - 1;

        int ans = 0;

        sort(b.begin() + 1, b.begin() + m + 1, [](auto& a, auto& b) { return a.se < b.se; });

        vector<int> suf_b(m + 2, 0);
        per(i, m, 1)
            suf_b[i] = suf_b[i + 1] + b[i].se;

        vector<int> suf_p(n + 2, 1);
        per(i, m, 1)
            suf_p[i] = (ll)suf_p[i + 1] * b[i].se % mod;

        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
        dp[0][0] = 1;
        rep(i, 1, m) {
            // int lim = b[i].se - suf_b[i + 1];
            // lim = max(lim, 1);
            // int cont = 1;
            // rep(j, lim, n)
            //     cont = supermod(cont + dp[i - 1][j]);
            // ans = supermod(ans + cont);

            // vector<int> suf(n + 2, 0);
            // per(j, n, 0) {
            //     suf[j] = suf[j + 1] + dp[i - 1][j];
            //     if (suf[j] >= mod)
            //         suf[j] -= mod;
            // }

            int cont;
            if (i < m) {
                const int lim = max(0, b[i].se - (suf_b[i + 1]));
                cont = (ll)dp[i - 1][lim] * suf_p[i + 1] % mod;
                ans += cont;
                if (ans >= mod)
                    ans -= mod;
            } else {
                const int lim = max(1, b[i].se);
                cont = dp[i - 1][lim];
                ans += cont;
                if (ans >= mod)
                    ans -= mod;
            }

            rep(j, 0, n) {
                // rep(k, 0, b[i].se) {
                //     if (j - k < 0)
                //         break;
                //     dp[i][j] += dp[i - 1][j - k];
                //     if (dp[i][j] >= mod)
                //         dp[i][j] -= mod;
                // }
                dp[i][j] = dp[i - 1][max(0, j - b[i].se)] * ll(b[i].se) % mod + dp[i - 1][j];
                dp[i][j] = supermod(dp[i][j]);
            }
        }

        int cur = 1;
        rep(i, 1, m) {
            cur = (ll)cur * b[i].se % mod;
        }
        ans += cur;

        cout << supermod(ans) << '\n';
    }

    return 0;
}