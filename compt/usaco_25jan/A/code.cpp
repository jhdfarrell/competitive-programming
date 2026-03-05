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

constexpr int maxn = 200010;

int n, q;
int a[maxn], c[maxn];
pair<int, int> ques[maxn];

ll dp[maxn][3];

void dfs(int x, const int m) {
    if ((x << 1) > n) {
        dp[x][0] = (a[x] < m ? 0 : c[x]);
        dp[x][1] = (a[x] == m ? 0 : c[x]);
        dp[x][2] = (a[x] > m ? 0 : c[x]);
        return;
    }

    dfs(x << 1, m);
    dfs(x << 1 | 1, m);

    rep(j, 0, 2)
        dp[x][j] = inf_ll;
    for (int lc = 0; lc < 3; ++lc) {
        for (int rc = 0; rc < 3; ++rc) {
            for (int cur = 0; cur < 3; ++cur) {
                ll cont = 0LL;
                if (cur == 0 && a[x] >= m)
                    cont += c[x];
                else if (cur == 1 && a[x] != m)
                    cont += c[x];
                else if (cur == 2 && a[x] <= m)
                    cont += c[x];
                cont += dp[x << 1][lc] + dp[x << 1 | 1][rc];
                if (min(lc, rc) <= cur && cur <= max(lc, rc)) {
                    dp[x][cur] = min(dp[x][cur], cont);
                } else if (min(rc, cur) <= lc && lc <= max(rc, cur)) {
                    dp[x][lc] = min(dp[x][lc], cont);
                } else {
                    dp[x][rc] = min(dp[x][rc], cont);
                }
            }
        }
    }
}

ll ans[maxn];

void pushup(int x, const int m) {
    if (!x) return;
    if ((x << 1) > n) {
        dp[x][0] = (a[x] < m ? 0 : c[x]);
        dp[x][1] = (a[x] == m ? 0 : c[x]);
        dp[x][2] = (a[x] > m ? 0 : c[x]);
    } else {
        rep(j, 0, 2)
            dp[x][j] = inf_ll;
        for (int lc = 0; lc < 3; ++lc) {
            for (int rc = 0; rc < 3; ++rc) {
                for (int cur = 0; cur < 3; ++cur) {
                    ll cont = 0LL;
                    if (cur == 0 && a[x] >= m)
                        cont += c[x];
                    else if (cur == 1 && a[x] != m)
                        cont += c[x];
                    else if (cur == 2 && a[x] <= m)
                        cont += c[x];
                    cont += dp[x << 1][lc] + dp[x << 1 | 1][rc];
                    if (min(lc, rc) <= cur && cur <= max(lc, rc)) {
                        dp[x][cur] = min(dp[x][cur], cont);
                    } else if (min(rc, cur) <= lc && lc <= max(rc, cur)) {
                        dp[x][lc] = min(dp[x][lc], cont);
                    } else {
                        dp[x][rc] = min(dp[x][rc], cont);
                    }
                }
            }
        }
    }
    pushup(x >> 1, m);
}

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    cin >> n;
    rep(i, 1, n)
        cin >> a[i] >> c[i];
    cin >> q;
    rep(idq, 1, q) {
        ques[idq].first = idq;
        cin >> ques[idq].second;
    }
    sort(ques + 1, ques + q + 1, [](auto& a, auto& b) { return a.se < b.se; });
    vector<pair<int, int>> pool_c(1);
    rep(i, 1, n) pool_c.emplace_back(i, a[i]);
    sort(pool_c.begin() + 1, pool_c.end(), [](auto& a, auto& b) { return a.second < b.second; });

    dfs(1, 0);
    for (int j = 1, i = 1, k = 1; j <= q; ++j) {
        while (i <= n && pool_c[i].second < ques[j].second) {
            pushup(pool_c[i].first, ques[j].second);
            ++i;
        }
        while (k <= n && pool_c[k].second <= ques[j].second) {
            pushup(pool_c[k].first, ques[j].second);
            ++k;
        }
        ans[ques[j].first] = dp[1][1];
    }

    rep(i, 1, q)
        cout << ans[i] << '\n';

    return 0;
}