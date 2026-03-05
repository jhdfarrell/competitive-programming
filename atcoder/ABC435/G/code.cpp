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
//     return (x >= mod ? x % mod : x < 0LL ? x % mod + mod : x);
// }

constexpr int maxn = 500010;

int n, m;
int f[maxn][3], g[maxn];
struct Cons {
    int l, r;
} cons[maxn];

int cnt_lft[maxn], cnt_rig[maxn], cnt_cover[maxn], cnt_double[maxn];

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    cin >> n >> m;
    rep(i, 1, n) {
        int l, r;
        cin >> l >> r;
        ++cnt_rig[r], ++cnt_lft[l];
        if (r - l + 1 >= 3)
            ++cnt_double[l + 2], --cnt_double[r + 1];
        ++cnt_cover[l], --cnt_cover[r + 1];
    }
    rep(i, 2, n + 1)
        cnt_cover[i] += cnt_cover[i - 1],
        cnt_double[i] += cnt_double[i - 1];
    assert(cnt_double[n + 1] == 0 && cnt_cover[n + 1] == 0);

    f[0][0] = f[0][1] = f[0][2] = 0;
    f[1][0] = f[1][1] = f[1][2] = 0;
    g[0] = g[1] = 1;
    rep(i, 2, n + 1) {
        g[i] = (g[i - 1] + f[i - 1][0] + f[i - 1][1] + f[i - 1][2]) % mod;
        f[i][0] = (g[i - 2] * cnt_a % mod + f[i - 2][0]) % mod
    }

    cout << (g[n + 1] % mod + mod) % mod << '\n';

    // f[0] = 0, g[0] = 1;
    // f[1] = 0, g[1] = 1;
    // rep(i, 1, n) {
    //     g[i] = (g[i - 1] + f[i - 1] * (ll)m) % mod;
    //     f[i] = ll(m - 1) * (g[i - 2] + f[i - 2]) % mod;
    // }
    // cout << ((f[n] + g[n]) % mod + mod) % mod << '\n';

    return 0;
}