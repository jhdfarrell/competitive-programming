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
        int n, k, l, r;
        cin >> n >> k >> l >> r;
        vector<int> a(n + 1, 0);
        for (int i = 1; i <= n; ++i)
            cin >> a[i];

        ll ans = 0LL;

        map<int, int> app;

        for (int i = 1, j = 1, dist = 0; i <= n; ++i) {
            if (!app[a[i]]++)
                ++dist;
            while (i - j + 1 > r) {
                if (!--app[a[j]])
                    --dist;
                ++j;
            }

            if (dist >= k) {
                while (dist > k) {
                    assert(j < i);
                    if (!--app[a[j]])
                        --dist;
                    ++j;
                }
                assert(dist == k);
                const int fst = j;
                if (i - fst + 1 >= l) {
                    while (dist == k) {
                        assert(j <= i);
                        if (!--app[a[j]])
                            --dist;
                        ++j;
                    }
                    --j, ++app[a[j]], ++dist;
                    const int scd = j;

                    ans += scd - fst + 1;
                    // while (i <= n && dist == k) {
                    //     ans += max(min(scd, i - l + 1) - max(fst, i - r + 1) + 1, 0);

                    //     ++i;
                    //     if (!app[a[i]]++)
                    //         ++dist;
                    // }
                    // if (i <= n)
                    //     --app[a[i]], --i, --dist;

                    while (j != fst) {
                        --j;
                        if (!app[a[j]]++)
                            ++dist;
                    }
                }
            }
        }

        cout << ans << '\n';
    }

    return 0;
}