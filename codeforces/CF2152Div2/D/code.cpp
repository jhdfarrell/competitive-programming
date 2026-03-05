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

int mylog2(int x) {
    int rtn = 0;
    while (x > 1)
        ++rtn, x >>= 1;
    return rtn;
}

constexpr int lowbit(int x) { return x & -x; }

int popcount(int x) {
    int rtn = 0;
    for (; x; x -= lowbit(x))
        rtn += 1;
    return rtn;
}

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int T; cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        vector<int> a(n + 1, 0);
        rep(i, 1, n)
            cin >> a[i];

        vector<int> lg2(n + 1, 0), ispow(n + 1, 0), pow_plus_one(n + 1, 0);
        rep(i, 1, n) {
            lg2[i] = lg2[i - 1] + mylog2(a[i]);
            ispow[i] = ispow[i - 1] + (popcount(a[i]) == 1);
            pow_plus_one[i] = pow_plus_one[i - 1] + (popcount(a[i] - 1) == 1 && popcount(a[i]) != 1);
        }

        rep(i, 1, m) {
            int l, r;
            cin >> l >> r;

            const int tot = lg2[r] - lg2[l - 1];
            const int cnt_ispow = ispow[r] - ispow[l - 1];
            const int cnt_pow_plus_one = pow_plus_one[r] - pow_plus_one[l - 1];
            const int ans = tot + (r - l + 1 - cnt_ispow) - ((cnt_pow_plus_one + 1) / 2);

            cout << ans << '\n';
        }
    }

    return 0;
}