/*
i love nfls!!!!!!!
-by huidong jin 25824
*/
// #include <bits/stdc++.h>
#include <algorithm>
#include <iostream>
#include <iomanip>
#include <set>
#include <map>
#include <unordered_map>
#include <vector>
#include <functional>
#include <cstdlib>
#include <cmath>
#include <cassert>
#include <stack>
#include <queue>
using namespace std;
typedef long long ll;

// #define ONLINE_JUDGE

constexpr int mod = 1000000007;
inline int mmod(const int x) {
    return x < mod ? x >= 0 ? x : x + mod >= 0 ? x + mod : (x % mod + mod) % mod : x - mod < mod ? x - mod : x % mod;
}
inline int mmod(const ll x) {
    return x < mod ? x >= 0 ? x : x + mod >= 0 ? x + mod : (x % mod + mod) % mod : x - mod < mod ? x - mod : x % mod;
}

constexpr int mlg = 63;

ll popcount(ll x) {
    ll rtn = 0;
    while (x)
        rtn += 1,
        x -= (x & -x);
    return rtn;
}

ll highest(ll x) {
    for (ll k = mlg - 1; k >= 0; --k)
        if (x & (1LL << k))
            return k;
}

void read(int& x) {
    x = 0;
    char c = getchar();
    while (c < '0' || c > '9')
        c = getchar();
    while (c >= '0' && c <= '9')
        x = x * 10 + c - '0',
        c = getchar();
}

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int T; cin >> T;
    while (T--) {
        ll n, l, r, k;
        cin >> n >> l >> r >> k;
        if (n & 1) {
            cout << l << '\n';
        } else {
            if (highest(r) <= highest(l) || n == 2LL) {
                cout << "-1\n";
                continue;
            }
            if (k <= n - 2) {
                cout << l << '\n';
                continue;
            }
            const ll higher = highest(l) + 1;
            cout << (1LL << higher) << '\n';
        }
    }

    return 0;
}