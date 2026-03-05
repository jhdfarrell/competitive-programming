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
// ll supermod(ll x) {
    // return (x >= mod ? x % mod : x < 0LL ? x % mod + mod : x);
// }

constexpr int maxn = 1000010 * 2;

int n, k;
int a[maxn];

int iter(int a, int b, int cur, int tms) {
    while (tms) {
        if (tms & 1) {
            cur = ((ll)a * cur + b) % mod;
        }
        b = ((ll)a * b + b) % mod;
        a = (ll)a * a % mod;
        tms >>= 1;
    }
    return cur;
}

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    cin >> n >> k;
    rep(i, 1, n) cin >> a[i];
    ll sum = 0LL;
    rep(i, 1, n) sum += a[i], sum %= mod;

    // k = 1000000000;
    rep(i, 1, n) {
        // ll ans = a[i];
        // for (int p = 1; p <= k; ++p)
            // ans = ((ll)(n - 2) * rev(n - 1) % mod * ans % mod + (ll)sum * rev((ll)n * (n - 1) % mod) % mod) % mod;
        const int ans = iter((ll)(n - 2) * rev(n - 1) % mod, (ll)sum * rev((ll)n * (n - 1) % mod) % mod, a[i], k);
        cout << supermod(ans) << ' ';
    }
    cout << '\n';

    return 0;
}