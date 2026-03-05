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

void solve(int l, int r, vector<int>& p, int idl, int idr, int prev = 0) {
    if (l == 0 && r == 0) {
        p[idl] = prev;
        return;
    }
    int base = 0;
    for (int k = 0; k <= 30; ++k)
        base = max(base, r & (1 << k));
    if ((l & base) && (r & base)) {
        solve(l ^ base, r ^ base, p, idl, idr, prev | base);
    } else {
        const int match_up = r - base + 1, match_down = base - l;
        const int match = min(r - base + 1, base - l);
        for (int i = idl + base - l - 1, cnt = 0; cnt < match; --i, ++cnt) {
            p[i] = (prev | base + cnt);
        }
        for (int i = idl + base - l, cnt = 1; cnt <= match; ++i, ++cnt) {
            p[i] = (prev | base - cnt);
        }
        if (match_up > match_down) {
            solve(base + match_down, r, p, idl + match * 2, idr, prev | base);
        } else if (match_down > match_up) {
            solve(l, base - match_up - 1, p, idl, idr - match * 2, prev);
        } else {
        }
    }
}

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif
    int T; cin >> T;
    while (T--) {
        int l, r;
        cin >> l >> r;
        const int n = r - l + 1;

        ll ans = 0LL;
        vector<int> p(n + 1, 0);

        solve(l, r, p, 1, n);

        ans = 0LL;
        for (int i = 1; i <= n; ++i)
            ans += p[i] | (l + i - 1);
        cout << ans << '\n';
        for (int i = 1; i <= n; ++i)
            cout << p[i] << ' ';
        cout << '\n';
    }

    return 0;
}