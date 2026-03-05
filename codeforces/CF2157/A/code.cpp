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
        int n;
        cin >> n;
        vector<int> a(n + 1, 0);
        rep(i, 1, n) cin >> a[i];

        vector<int> cnt(n + 1, 0);
        rep(i, 1, n) cnt[a[i]] += 1;

        // int ans = inf_int;
        // for (int x = 0; x <= n; ++x) {
        //     int cur = 0;
        //     rep(i, 0, n) {
        //         if (cnt[i] < x)
        //             cur += cnt[i];
        //         else
        //             cur += cnt[i] - x;
        //     }
        //     ans = min(ans, cur);
        // }

        int ans = 0;
        for (int i = 0; i <= n; ++i) {
            if (cnt[i] < i) {
                ans += cnt[i];
            } else {
                ans += cnt[i] - i;
            }
        }

        cout << ans << '\n';
    }

    return 0;
}