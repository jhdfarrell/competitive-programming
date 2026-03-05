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

constexpr int maxn = 200010;

int n;
int p[maxn], q[maxn];

ll ans = 0LL;

void solve(int pos, int l, int r, ll cont = 0LL) {
    if (l == r) {
        if (cont > ans)
            ans = cont;
        return;
    }
    int mx_lft = 0, mx_rig = 0;
    rep(k, l, pos - 1) mx_lft = max(mx_lft, p[k]);
    rep(k, pos + 1, r) mx_rig = max(mx_rig, p[k]);
    if (pos > l)
        solve(q[mx_lft], l, pos - 1, cont + pos - q[mx_lft]);
    if (pos < r)
        solve(q[mx_rig], pos + 1, r, cont + q[mx_rig] - pos);
}

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    cin >> n;
    rep(i, 1, n) cin >> p[i];

    rep(i, 1, n) q[p[i]] = i;

    solve(q[n], 1, n, 0LL);

    cout << ans << '\n';

    return 0;
}