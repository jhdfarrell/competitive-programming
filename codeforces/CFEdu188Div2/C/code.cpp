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

ll gcd(ll a, ll b) {
    return !b ? a : gcd(b, a % b);
}

ll lcm(ll a, ll b) {
    return a / gcd(a, b) * b;
}

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int T; cin >> T;
    while (T--) {
        ll a[3], t;
        cin >> a[0] >> a[1] >> a[2] >> t;

        ll ans[3] = {};
        for (int i = 0; i < 3; ++i)
            ans[i] = 6LL * (t / a[i]);

        for (int i = 0; i < 3; ++i) {
            for (int j = i + 1; j < 3; ++j) {
                const ll lcm_ij = lcm(a[i], a[j]);
                const ll cont = -3LL * (t / lcm_ij);
                ans[i] += cont;
                ans[j] += cont;
            }
        }

        const ll lcm_012 = lcm(lcm(a[0], a[1]), a[2]);
        const ll cont = 2LL * (t / lcm_012);
        for (int i = 0; i < 3; ++i)
            ans[i] += cont;

        for (int i = 0; i < 3; ++i)
            cout << ans[i] << ' ';
        cout << '\n';
    }

    return 0;
}