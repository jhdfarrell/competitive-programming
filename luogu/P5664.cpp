// #include <bits/stdc++.h>
#include <algorithm>
#include <iostream>
#include <iomanip>
#include <set>
#include <map>
#include <unordered_map>
#include <vector>
#include <functional>
#include <cstdlib>
#include <cmath>
#include <cassert>
#include <stack>
#include <queue>
using namespace std;
typedef long long ll;

inline void massert(const bool exp) {
    if (!exp) {
#ifndef ONLINE_JUDGE
        while (1);
#endif
        return;
    }
}

constexpr int mod = 998244353;
inline int mmod(const int x) {
    return x < mod ? x >= 0 ? x : x + mod >= 0 ? x + mod : (x % mod + mod) % mod : x - mod < mod ? x - mod : x % mod;
}
inline ll mmod(const ll x) {
    return x < mod ? x >= 0 ? x : x + mod >= 0 ? x + mod : (x % mod + mod) % mod : x - mod < mod ? x - mod : x % mod;
}

constexpr int maxn = 110, maxm = 2010;
// constexpr int maxn = 15, maxm = 25;

int n, m;
int a[maxn][maxm], sum[maxn];

int dp[2][maxn * 2];

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    cin >> n >> m;
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            cin >> a[i][j];
            sum[i] = mmod(sum[i] + a[i][j]);
        }
    }

    int ans = 1;
    for (int i = 1; i <= n; ++i)
        ans = ((ll)ans * (1LL + sum[i])) % mod;
    ans = mmod(ans - 1);

    for (int exc = 1; exc <= m; ++exc) {
        // for (int j = n; j >= 0; --j)
        //     for (int k = n; k >= 0; --k)
        //         dp[j][k] = 0;
        // dp[0][0] = 1;
        // for (int i = 1; i <= n; ++i) {
        //     for (int j = i - 1; j >= 0; --j) {
        //         for (int k = i - 1; k >= 0; --k) {
        //             if (j + k > n)
        //                 continue;
        //             dp[j + 1][k] = mmod(dp[j + 1][k] + dp[j][k] * (ll)(sum[i] - a[i][exc]));
        //             dp[j][k + 1] = mmod(dp[j][k + 1] + dp[j][k] * (ll)(a[i][exc]));
        //             // dp[j + 1][k + 1] = mmod(dp[j + 1][k + 1] + dp[j][k] * (ll)(sum[i] - a[i][exc]) % mod * (ll)(a[i][exc]));
        //         }
        //     }
        // }

        for (int j = -n; j <= n; ++j)
            dp[0][j + (n + 1)] = 0;
        dp[0][0 + (n + 1)] = 1;
        for (int i = 1; i <= n; ++i) {
            const int id_cur = (i & 1);
            const int id_lst = !(i & 1);
            for (int j = -n; j <= n; ++j) {
                dp[id_cur][j + (n + 1)] = (dp[id_lst][j + (n + 1)] + dp[id_lst][j - 1 + (n + 1)] * (ll)(a[i][exc]) + dp[id_lst][j + 1 + (n + 1)] * (ll)(sum[i] - a[i][exc])) % mod;
            }
        }

        // for (int ln = 1; ln <= n; ++ln) {
            // for (int j = ln / 2 + 1; j <= ln; ++j) {
            //     const int neg_cont = dp[ln - j][j];
            //     ans = mmod(ans - neg_cont);
            // }
        // }
        for (int more = 1; more <= n; ++more) {
            ans = mmod(ans - dp[n & 1][more + (n + 1)]);
        }
    }

    cout << mmod(ans) << '\n';

    return 0;
}