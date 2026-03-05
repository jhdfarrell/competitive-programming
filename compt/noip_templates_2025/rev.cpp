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

int mod = 1000000007;
int fstpow(ll base, int exp) {
    ll rtn = 1LL;
    while (exp) {
        if (exp & 1)
            rtn = rtn * base % mod;
        base = base * base % mod, exp >>= 1;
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

constexpr int maxn = 3000010;
int ans[maxn];
int cnt_pr = 0;
int prs[maxn / 3];

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int n, p;
    cin >> n >> p;
    mod = p;

    ans[1] = 1;
    cout << "1\n";
    // for (int i = 2; i <= n; ++i) {
    //     if (!ans[i]) {
    //         ans[i] = fstpow(i, p - 2);
    //         prs[++cnt_pr] = i;
    //     } else {
    //         for (int j = 1; j <= cnt_pr; ++j) {
    //             const int prod = prs[j] * i;
    //             if (prod > n) break;
    //             ans[prod] = (ll)ans[prs[j]] * ans[i] % p;
    //             if (!(i % prs[j])) break;
    //         }
    //     }
    //     cout << ans[i] << '\n';
    // }
    for (int i = 2; i <= n; ++i) {
        ans[i] = -(p / i) * (ll)ans[p % i] % p;
        if (ans[i] < 0)
            ans[i] += p;
        cout << ans[i] << '\n';
    }

    return 0;
}