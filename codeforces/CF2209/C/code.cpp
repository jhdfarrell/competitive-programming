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

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int T; cin >> T;
    while (T--) {
        int n;
        cin >> n;

        auto ask = [&](int i, int j) -> bool {
            assert(1 <= i && i <= n * 2 && 1 <= j && j <= n * 2 && i != j);
            cout << "? " << i << ' ' << j << endl;
            int rtn;
            cin >> rtn;
            return rtn == 0;
        };

        int ans = 0;
        auto out = [&]() {
            cout << "! " << ans << endl;
        };

        for (int i = 2; i <= n; ++i) {
            const int r = ask(2 * i - 1, 2 * i);
            if (!r) {
                ans = 2 * i;
                break;
            }
        }

        if (ans) {
            out();
            continue;
        }

        const int r1 = ask(2, 3);
        if (!r1) {
            ans = 2;
            out();
            continue;
        }

        const int r2 = ask(2, 4);
        if (!r2) {
            ans = 2;
        } else {
            ans = 1;
        }

        out();
    }

    return 0;
}