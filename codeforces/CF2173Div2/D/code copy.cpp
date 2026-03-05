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

        ll ans = 0LL;
        for (int p2 = 0; p2 <= min(tmp, 100LL); ++p2) {
            n = tmp1, k = tmp;
            k -= p2;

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
            ll mark = 0LL;
            k = p2;
            while (k > 0) {
                while (!(n & 1))
                    n >>= 1;
                if (n == 1) {
                    ans2 += k;
                    break;
                }

                const int a = popcount(n);
                int b = popcount(n + 1);
                int bestj = 0;
                for (int j = 0; j < 30; ++j) {
                    const ll m = n + (1LL << j);
                    const int new_b = popcount(m);
                    if (new_b <= b) {
                        b = new_b, bestj = j;
                    }
                }

                n += (1LL << bestj);
                ans2 += a - popcount(n) + 1;

                k -= 1;
            }

            ans = max(ans, ans1 + ans2);
        }

        cout << ans << '\n';
    }

    return 0;
}