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

inline void massert(const bool exp) {
    if (!exp) {
#ifndef ONLINE_JUDGE
        while (1);
#endif
        return;
    }
}

constexpr int mod = 1000000007;
inline int mmod(const int x) {
    return x < mod ? x >= 0 ? x : x + mod >= 0 ? x + mod : (x % mod + mod) % mod : x - mod < mod ? x - mod : x % mod;
}

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int T; cin >> T;
    while (T--) {
        ll n;
        cin >> n;

        bool ans = false;

        for (ll k = 0LL; k < 62LL; ++k) {
            if ((1LL << k + 1LL) <= n)
                continue;

            if (!(k & 1LL) && (n >> k / 2LL & 1LL))
                continue;

            bool cur = true;
            for (ll i = k, j = 0; i >= 0; i -= 1LL, j += 1LL) {
                if ((n >> i & 1LL) != (n >> j & 1LL)) {
                    cur = false;
                    break;
                }
            }

            if (cur)
                ans = true;
        }

        cout << (ans ? "yes" : "no") << '\n';
    }

    return 0;
}