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
ll supermod(ll x) {
    return (x >= mod ? x % mod : x < 0LL ? x % mod + mod : x);
}

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int n, m;
    cin >> n >> m;
    vector<int> a(n + 1, 0);
    rep(i, 1, n)
        cin >> a[i];
    vector<int> c(m + 1, 0);
    rep(i, 1, m)
        cin >> c[i];

    vector<int> lb(n + 1, 0), rb(n + 1, n + 1);
    stack<int> stk;
    rep(i, 1, n) {
        while (!stk.empty() && a[stk.top()] > a[i])
            rb[stk.top()] = i,
            stk.pop();
        stk.push(i);
    }
    while (!stk.empty())
        stk.pop();
    per(i, n, 1) {
        while (!stk.empty() && a[stk.top()] >= a[i])
            lb[stk.top()] = i,
            stk.pop();
        stk.push(i);
    }

    vector<int> diff_coeff(m + 2, 0), diff_const(m + 2, 0);

    auto madd = [](int& var, int d) {
        var = (var + d) % mod;
    };

    rep(i, 1, n)
        madd(diff_const[1], rev(a[i]) * (ll)i % mod * ll(n - i + 1) % mod);

    rep(i, 1, n) {
        const int b = a[i];
        const int L = lb[i] + 1, R = rb[i] - 1;

        if (L > R)
            continue;

        int lt = 1, rt = m;
        while (lt <= rt) {
            const int mid = lt + rt >> 1;
            if (c[mid] <= b - 1)
                lt = mid + 1;
            else
                rt = mid - 1;
        }
        const int klim = lt - 1;

        const int rev_b = rev(b);
        const int cnt = (i - L + 1) * ll(R - i + 1) % mod;

        madd(diff_const[1], -rev_b * (ll)cnt % mod);

        madd(diff_const[1], rev_b * (ll)cnt % mod), madd(diff_const[klim + 1], -rev_b * (ll)cnt % mod);
        madd(diff_coeff[1], rev_b * (ll)cnt % mod), madd(diff_coeff[klim + 1], -rev_b * (ll)cnt % mod);

        madd(diff_coeff[klim + 1], cnt);
        madd(diff_const[klim + 1], (-b + 2) * (ll)cnt % mod);
    }

    for (int i = 1; i <= m; ++i)
        madd(diff_coeff[i], diff_coeff[i - 1]),
        madd(diff_const[i], diff_const[i - 1]);

    for (int i = 1; i <= m; ++i) {
        const int k = c[i];
        int ans = ((ll)diff_coeff[i] * k + diff_const[i]) % mod;
        ans = (ans % mod + mod) % mod;
        cout << ans << '\n';
    }

    return 0;
}
