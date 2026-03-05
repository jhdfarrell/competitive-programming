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

constexpr ll maxpos = 1000000000000LL;

ll chart[1000010LL];

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int T; cin >> T;
    while (T--) {
        ll x, y, k;
        cin >> x >> y >> k;

        if (y == 1LL) {
            cout << "-1\n";
            continue;
        } else if (k < y) {
            cout << k << '\n';
            continue;
        }

        bool invalid = false;

        ll lft = k;
        ll r = 0LL;
        while (r < x) {
            // const ll cur_minus = (lft + 2 * y - 2LL) / (y - 1LL);
            // const ll cur_minus = max((lft + y) / y, (lft - 1LL) / (y - 1LL));
            ll cur_minus = (lft - 1LL) / (y - 1LL);
            if ((lft + cur_minus) / y != cur_minus)
                cur_minus += 1LL;
            const ll p = min((cur_minus * y - lft + y - 1LL) / cur_minus, x - r);
            assert(p >= 1LL);
            assert((lft + p * cur_minus) / y == cur_minus);
            assert((lft + cur_minus) / y == cur_minus);
            lft += cur_minus * p;
            r += p;
            if (lft > maxpos) {
                invalid = true;
                break;
            }
        }

        if (invalid)
            cout << "-1\n";
        else
            cout << lft << '\n';
    }

    return 0;
}


