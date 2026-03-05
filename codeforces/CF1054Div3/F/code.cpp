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
        int h, d;
        cin >> h >> d;

        int lt = 0, rt = d;
        while (lt <= rt) {
            const int mid = lt + rt >> 1;
            const int quot_low = d / (mid + 1);
            const int cnt_hig = d % (mid + 1), cnt_low = (mid + 1) - cnt_hig;
            const ll cost = (1LL + quot_low) * quot_low / 2LL * cnt_low + (1LL + quot_low + 1LL) * (quot_low + 1LL) / 2LL * cnt_hig;
            const bool checked = (cost - mid < h);
            if (checked)
                rt = mid - 1;
            else
                lt = mid + 1;
        }

        const int ans = rt + 1 + d;
        cout << ans << '\n';
    }

    return 0;
}