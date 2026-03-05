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
// ll supermod(ll x) {
//     return (x >= mod ? x % mod : x < 0LL ? x % mod + mod : x);
// }

int popcount(ll x) {
    int rtn = 0;
    for (; x; x -= (x & -x))
        ++rtn;
    return rtn;
}

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int T; cin >> T;
    while (T--) {
        ll n, k;
        cin >> n >> k;
        ll tmp = k, tmp1 = n;

        ll ans1 = 0LL;
        while (k > 0) {
            while (!(n & 1))
                n >>= 1;
            if (n == 1) {
                ans1 += k;
                break;
            }
            const int a = popcount(n);
            n += (n & -n);
            const int b = popcount(n);
            const int diff = a - b + 1;
            ans1 += diff;

            k -= 1;
        }

        ll ans2 = 0LL;
        n = tmp1, k = tmp;
        if (k <= 100) {
            vector<vector<vector<int>>> dp(30, vector<vector<int>>(k + 1, vector<int>(2, 0)));
            rep(i, 0, 29) {
                rep(j, 0, k) {
                    if (n >> i & 1) {
                        dp[i][j][1] = (i ? max(dp[i - 1][j][1] + 1, (j ? dp[i - 1][j - 1][0] + 1 : -inf_int)) : (j ? 1 : -inf_int));
                        dp[i][j][0] = (i ? dp[i - 1][j][0] : 0);
                    } else {
                        dp[i][j][1] = (i ? (j ? dp[i - 1][j - 1][1] + 1 : -inf_int) : -inf_int);
                        dp[i][j][0] = (i ? dp[i - 1][j][0] : 0);
                    }
                    dp[i][j][0] = max(dp[i][j][0], dp[i][j][1]);
                }
            }
            ans2 = dp[29][k][0];
        }

        const ll ans = max(ans1, ans2);
        cout << ans << '\n';
    }

    return 0;
}