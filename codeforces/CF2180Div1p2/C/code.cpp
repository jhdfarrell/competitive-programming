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
// ll supermod(ll x) {
//     return (x >= mod ? x % mod : x < 0LL ? x % mod + mod : x);
// }

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int T; cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;

        vector<int> a(m + 1, 0);

        if (m & 1) {
            rep(i, 1, m)
                a[i] = n;
        } else {
            rep(i, 1, m)
                a[i] = n;
            int free = 0;
            for (int k = 29; k >= 0; --k) {
                const ll cont = 1LL << k;
                if (n >> k & 1) {
                    if (free < m) {
                        ++free;
                        a[free] ^= cont;
                    } else {
                        a[1] ^= cont;
                    }
                } else {
                    rep(i, 1, free / 2 * 2)
                        a[i] ^= cont;
                }
            }
        }

        ll sum = 0LL;
        rep(i, 1, m)
            sum += a[i];
        if (sum <= n * (m - 1)) {
            rep(i, 1, m - 1)
                a[i] = n;
            a[m] = 0;
        } else {
            // cerr << "suc\n";
        }

        rep(i, 1, m)
            cout << a[i] << ' ';
        cout << '\n';


        ll xor_sum = 0LL;
        sum = 0LL;
        rep(i, 1, m) {
            xor_sum ^= a[i], sum += a[i];
            assert(a[i] >= 0 && a[i] <= n);
        }
        // cerr << "xor_sum: " << xor_sum << ',' << sum << '\n';
        assert(xor_sum == n);
    }

    return 0;
}