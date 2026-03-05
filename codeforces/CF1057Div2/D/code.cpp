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
#define int ll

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

constexpr ll inf_ll = 0x3fffffffffffffffLL;

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int T; cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<int> a(n + 1, 0);
        for (int i = 1; i <= n; ++i)
            cin >> a[i];

        auto med = [](int a, int b, int c) {
            if (a <= b && b <= c || c <= b && b <= a)
                return b;
            else if (b <= a && a <= c || c <= a && a <= b)
                return a;
            else
                return c;
        };

        auto calc2 = [](int a, int b) {
            return a <= b ? b - a : a - b;
        };

        auto calc3 = [&med, &calc2](int a, int b, int c) {
            const int m = med(a, b, c);
            return calc2(a, m) + calc2(b, m) + calc2(c, m);
        };

        auto solve = [&n, &a, &calc2, &calc3]() {
            vector<ll> f(n + 1, inf_ll);

            f[0] = 0LL;
            f[2] = calc2(a[1], a[2]);
            for (int i = 3; i <= n; ++i) {
                const ll group2 = f[i - 2] + calc2(a[i - 1], a[i]);
                const ll group3 = f[i - 3] + calc3(a[i - 2], a[i - 1], a[i]);
                f[i] = min(group2, group3);
            }

            return f[n];
        };

        auto shift_right = [&n, &a]() {
            vector<int> b(n + 1, 0);
            for (int i = 1; i <= n; ++i) {
                if (i == 1)
                    b[i] = a[n];
                else
                    b[i] = a[i - 1];
            }
            a = b;
        };

        ll ans = inf_ll;
        for (int i = 0; i <= 2; ++i) {
            const ll cur = solve();
            ans = min(ans, cur);
            shift_right();
        }

        cout << ans << '\n';
    }

    return 0;
}