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

        map<int, int> appj, appp;

        for (int i = 1, j = 1, p = 1, distj = 0, distp = 0; i <= n; ++i) {
            if (!appj[a[i]]++)
                ++distj;
            if (!appp[a[i]]++)
                ++distp;

            while (distj > k) {
                if (!--appj[a[j]])
                    --distj;
                ++j;
            }

            while (distp > k) {
                if (!--appp[a[p]])
                    --distp;
                ++p;
            }

            while (distp == k) {
                if (appp[a[p]] > 1) {
                    --appp[a[p]];
                    ++p;
                } else {
                    break;
                }
            }

            // assert(distp == distj && p >= j);
            if (distj == k && i - p + 1 <= r && i - j + 1 >= l) {
                const int cur_cont = (min(p, i - l + 1) - max(j, i - r + 1) + 1);
                ans += cur_cont;
            }
        }

        cout << ans << '\n';
    }

    return 0;
}