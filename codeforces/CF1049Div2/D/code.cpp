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

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int T; cin >> T;
    while (T--) {
        int n;
        cin >> n;
        struct Segment {
            int l, r;
        };
        vector<Segment> segs(n + 1);
        for (int i = 1; i <= n; ++i)
            cin >> segs[i].l >> segs[i].r;

        ll ans = 0LL;

        sort(segs.begin() + 1, segs.end(), [](auto a, auto b) { return a.l + a.r > b.l + b.r; });

        if (n & 1) {
            vector<ll> pre_l(n + 1, 0LL);
            vector<ll> pre_r(n + 1, 0LL);
            for (int i = 1; i <= n; ++i) {
                pre_l[i] = pre_l[i - 1] + segs[i].l;
                pre_r[i] = pre_r[i - 1] + segs[i].r;
            }

            for (int i = 1; i <= n; ++i) {
                ll cur;
                if (i <= n / 2) {
                    cur = (pre_r[n / 2 + 1] - segs[i].r) - (pre_l[n] - pre_l[n / 2 + 1]);
                } else {
                    cur = pre_r[n / 2] - (pre_l[n] - pre_l[n / 2] - segs[i].l);
                }
                ans = max(ans, cur);
            }
        } else {
            for (int i = 1; i <= n / 2; ++i)
                ans += segs[i].r;
            for (int i = n / 2 + 1; i <= n; ++i)
                ans -= segs[i].l;
        }

        for (int i = 1; i <= n; ++i) {
            ans += segs[i].r - segs[i].l;
        }

        cout << ans << '\n';
    }

    return 0;
}