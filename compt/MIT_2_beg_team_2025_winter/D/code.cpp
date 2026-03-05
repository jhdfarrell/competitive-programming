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

ll gcd(ll a, ll b) {
    return !b ? a : gcd(b, a % b);
}

int mylg2(ll x) {
    int rtn = 0;
    while (x >= 1)
        rtn += 1, x >>= 1;
    return rtn;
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
        rep(i, 1, n)
            cin >> a[i];
        sort(a.begin() + 1, a.end());

        vector<int> lcm_pres(n + 1, 1);
        rep(i, 1, n) {
            if ((ll)lcm_pres[i - 1] * a[i] / gcd(lcm_pres[i - 1], a[i]) > 1000000000)
                lcm_pres[i] = inf_int;
            else
                lcm_pres[i] = (ll)lcm_pres[i - 1] * a[i] / gcd(lcm_pres[i - 1], a[i]);
        }

        int ans = -1;
        int gcd_suf = 0;
        per(i, n, 2) {
            gcd_suf = gcd(gcd_suf, a[i]);
            if (gcd_suf % lcm_pres[i - 1] == 0)
                ans = gcd_suf;
        }

        cout << ans << '\n';
    }

    return 0;
}