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

constexpr int maxn = 200010;
constexpr int mlg = 10;

int n, m, a[maxn], b[maxn];
map<int, int> rems[mlg * 2];

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    cin >> n >> m;
    rep(i, 1, n) cin >> a[i];

    rep(i, 1, n) {
        b[i] = 0;
        int tmp = a[i];
        while (tmp > 0)
            tmp /= 10, ++b[i];
        --b[i];

        rems[b[i]][a[i] % m] += 1;
    }

    ll ans = 0LL;

    for (int i = 1; i <= n; ++i) {
        ll tmp = a[i];
        for (int j = 0; j < mlg; ++j) {
            tmp = tmp * 10LL;
            const int req = (m - tmp % m) % m;
            ans += rems[j][req];
        }
    }

    cout << ans << '\n';

    return 0;
}