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

inline int binarySearchRt(int lt, int rt, function<bool(int)> &&check) {
    while (lt <= rt) {
        const int mid = lt + rt >> 1;
        if (check(mid)) lt = mid + 1;
        else rt = mid - 1;
    }
    return lt - 1;
}

inline int binarySearchLt(int lt, int rt, function<bool(int)> &&check) {
    while (lt <= rt) {
        const int mid = lt + rt >> 1;
        if (check(mid)) rt = mid - 1;
        else lt = mid + 1;
    }
    return rt + 1;
}

signed main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    #endif

    auto solve = [](const ll L, const ll R) -> pair<ll, ll> {
        constexpr ll attempt = 100;
        ll mx = 0, mx_l = L;
        const ll LBound = min(L + attempt, R);
        for (ll l = L; l <= LBound; ++l) {
            const ll rBound = max(R - attempt, l);
            for (ll r = R; r >= rBound; --r) {
                if (r - l <= mx) break;
                if (__gcd(l, r) == 1)
                    mx = r - l, mx_l = l;
            }
        }
        return { mx_l, mx_l + mx };
    };

    int T; cin >> T;
    while (T--) {
        ll L, R, G;
        cin >> L >> R >> G;
        const ll lft = (L + G - 1) / G, rig = R / G;
        if (lft > rig) {
            cout << "-1 -1\n";
            continue;
        }
        if (lft == 1LL) {
            cout << 1LL * G << ' ' << rig * G << '\n';
            continue;
        }
        const auto ans_shk = solve(lft, rig);
        if (ans_shk.first == ans_shk.second) {
            cout << "-1 -1\n";
            continue;
        }
        cout << ans_shk.first * G << ' ' << ans_shk.second * G << '\n';
    }

    return 0;
}