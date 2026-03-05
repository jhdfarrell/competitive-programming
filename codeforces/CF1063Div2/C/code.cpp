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
        vector<int> a(n + 1, 0), b(n + 1, 0);
        rep(i, 1, n) cin >> a[i];
        rep(i, 1, n) cin >> b[i];
        vector<int> a_max(n + 2, 0), a_min(n + 2, inf_int);
        vector<int> b_max(n + 2, 0), b_min(n + 2, inf_int);
        rep(i, 1, n) a_max[i] = max(a_max[i - 1], a[i]), a_min[i] = min(a_min[i - 1], a[i]);
        per(i, n, 1) b_max[i] = max(b_max[i + 1], b[i]), b_min[i] = min(b_min[i + 1], b[i]);

        ll ans = 0LL;

        for (int r = 1; r <= n * 2; ++r) {
            const int r_up_lim = upper_bound(a_max.begin() + 1, a_max.begin() + n + 1, r) - a_max.begin() - 1;
            const int r_down_lim = n - (upper_bound(b_max.rbegin() + 1, b_max.rbegin() + n + 1, r) - b_max.rbegin() - 1) + 1;
            if (r_up_lim < r_down_lim)
                continue;

            int lt = 1, rt = r;
            while (lt <= rt) {
                const int mid = lt + rt >> 1;
                const int l_up_lim = n - (lower_bound(a_min.rbegin() + 1, a_min.rbegin() + n + 1, mid) - a_min.rbegin()) + 1;
                const int l_down_lim = lower_bound(b_min.begin() + 1, b_min.begin() + n + 1, mid) - b_min.begin();
                const int up_lim = min(l_up_lim, r_up_lim), down_lim = max(r_down_lim, l_down_lim);
                if (up_lim < down_lim)
                    rt = mid - 1;
                else
                    lt = mid + 1;
            }
            --lt;

            ans += lt;
        }

        cout << ans << '\n';
    }

    return 0;
}