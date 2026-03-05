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

    int T;
    cin >> T;
    while (T--) {
        string str;
        cin >> str;
        const int n = str.length();
        str = " " + str;

        int ans = 0;

        // for (int l = 1; l <= n; ++l) {
        //     if (l == 'I')
        //         continue;
        //     int r = l;
        //     while (r + 2 <= n && str[r + 1] == 'I' && str[r + 2] != 'I')
        //         r += 2;

        //     int cnt_m = 0, cnt_t = 0, cnt_i;
        //     rep(k, l, r)
        //         if (str[k] == 'M')
        //             ++cnt_m;
        //         else if (str[k] == 'I')
        //             ++cnt_i;
        //         else
        //             ++cnt_t;

        //     ans += min(cnt_m, cnt_t / 2);

        //     l = r;
        // }

        for (int l = 1; l <= n; ++l) {
            if (str[l] == 'I')
                continue;
            int r = l;
            int cnt_m = 0, cnt_t = 0;
            if (str[l] == 'M')
                ++cnt_m;
            else {
                assert(str[l] == 'T');
                ++cnt_t;
            }
            while (r + 2 <= n && str[r + 2] != 'I' && str[r + 1] == 'I')
                r += 2, cnt_m += (str[r] == 'M'), cnt_t += (str[r] == 'T');
            assert(cnt_m + cnt_t + (r - l + 1) / 2 == r - l + 1);

            ans += min(cnt_m, cnt_t / 2);

            l = r;
        }

        cout << ans << '\n';
    }

    return 0;
}