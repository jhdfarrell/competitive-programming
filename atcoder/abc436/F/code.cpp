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

constexpr int maxn = 1000010;

int n, a[maxn];

struct TreeArr {
    int arr[maxn];
    constexpr int lowbit(int x) { return x & -x; };
    void add(int id, int d) {
        for (; id <= n; id += lowbit(id))
            arr[id] += d;
    }
    int ask(int id) {
        int rtn = 0;
        for (; id; id -= lowbit(id))
            rtn += arr[id];
        return rtn;
    }
} tree;

int q[maxn];

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    cin >> n;
    rep(i, 1, n)
        cin >> a[i];
    rep(i, 1, n)
        q[a[i]] = i;

    ll ans = 0LL;

    rep(b, 1, n) {
        const int i = q[b];
        const int l_cnt = tree.ask(i - 1), r_cnt = b - 1 - tree.ask(i);

        const ll cont = (l_cnt + 1LL) * (r_cnt + 1LL);
        ans += cont;

        tree.add(i, 1);
    }

    // rep(i, 1, n) {
    //     const int cont = (i - 1) - tree.ask(a[i]) + 1;
    //     ans += cont;
    //     tree.add(a[i], 1);
    // }

    cout << ans << '\n';

    return 0;
}