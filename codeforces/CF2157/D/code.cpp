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

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int T; cin >> T;
    while (T--) {
        int n, l, r;
        cin >> n >> l >> r;
        vector<int> a(n + 1, 0);
        rep(i, 1, n) cin >> a[i];
        sort(a.begin() + 1, a.begin() + n + 1);

        vector<ll> s(n + 1, 0), t(n + 1, 0);
        rep(i, 1, n) s[i] = s[i - 1] + a[i];
        rep(i, 1, n) t[i] = t[i - 1] + a[n - i + 1];

        ll ans = 0LL;

        // rep(x, 0, n) {
        //     rep(y, 0, n - x) {
        //         ll cur;
        //         if (x >= y) {
        //             cur = l * (x - y) + t[y] - s[x];
        //         } else {
        //             cur = r * (x - y) + t[y] - s[x];
        //         }
        //         ans = max(ans, cur);
        //     }
        // }

        vector<ll> pres_ycont(n + 1, 0LL);
        rep(y, 1, n) {
            pres_ycont[y] = max(pres_ycont[y - 1], t[y] - (ll)l * y);
        }

        vector<ll> pres_xcont(n + 1, 0LL);
        rep(x, 1, n) {
            pres_xcont[x] = max(pres_xcont[x - 1], (ll)r * x - s[x]);
        }

        rep(x, 0, n) {
            const ll cont = (ll)l * x - s[x] + pres_ycont[min(n - x, x)];
            ans = max(ans, cont);
        }

        rep(y, 0, n) {
            const ll cont = t[y] - (ll)r * y + pres_xcont[min(n - y, y)];
            ans = max(ans, cont);
        }

        cout << ans << '\n';
    }

    return 0;
}