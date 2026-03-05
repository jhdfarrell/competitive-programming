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
#define int ll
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
// ll supermod(ll x) {
//     return (x >= mod ? x % mod : x < 0LL ? x % mod + mod : x);
// }

signed main() {
    // #ifdef ONLINE_JUDGE
    //     ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    // #endif

    vector<int> nums;
    vector<char> opers;
    nums.push_back(0), opers.push_back(' ');
    opers.push_back('+');
    char c = getchar();
    while (!(c >= '0' && c <= '9' || c == '+' || c == '-' || c == '*'))
        c = getchar();
    while ((c >= '0' && c <= '9' || c == '+' || c == '-' || c == '*')) {
        int cur = 0;
        while (c >= '0' && c <= '9')
            cur = cur * 10 + c - '0', c = getchar();
        nums.push_back(cur);
        if (c == '+' || c == '-' || c == '*') {
            opers.push_back(c);
            c = getchar();
        }
    }

    const int n = nums.size() - 1, m = opers.size() - 1;

    ll ans = 0LL;

    for (int l = 1; l <= n; ++l) {
        int r = l;
        while (r + 1 <= n && opers[r + 1] == '*') {
            ++r;
        }

        ll block = 1LL;
        rep(k, l, r)
            block = (ll)block * nums[k] % mod;
        if (opers[l] == '+')
            ans = (ans + block) % mod;
        else
            ans = (ans - block) % mod;

        l = r;
    }

    cout << (ans % mod + mod) % mod << '\n';

    int q;
    cin >> q;
    while (q--) {
        int k;
        string tmp_c;
        cin >> k >> tmp_c;
        ++k;
        const char c = tmp_c[0];
        if (c == '*' || opers[k] != '*') {
            // cout << ans << '\n';
            continue;
        }

        opers[k] = c;
        ll ans = 0LL;

        for (int l = 1; l <= n; ++l) {
            int r = l;
            while (r + 1 <= n && opers[r + 1] == '*') {
                ++r;
            }

            ll block = 1LL;
            rep(k, l, r)
                block = (ll)block * nums[k] % mod;
            if (opers[l] == '+')
                ans = (ans + block) % mod;
            else
                ans = (ans - block) % mod;

            l = r;
        }

        cout << (ans % mod + mod) % mod << '\n';
    }

    return 0;
}