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
        int n;
        cin >> n;
        vector<int> a(n + 1, 0);
        for (int i = 1; i <= n; ++i)
            cin >> a[i];

        sort(a.begin() + 1, a.end());
        vector<pair<int, int>> disks;
        for (int i = 1; i <= n; ++i) {
            if (disks.empty() || disks.back().first != a[i]) {
                disks.push_back(make_pair(a[i], 1));
            } else {
                ++((--disks.end())->second);
            }
        }

        sort(disks.begin(), disks.end(), [](pair<int, int> a, pair<int, int> b) { return a.second > b.second; });

        ll diff = 0LL;
        int cnt = 0;
        for (auto disk : disks) {
            if ((disk.first & 1) == 0)
                continue;
            ++cnt;
            if (cnt & 1)
                diff += disk.second;
            else
                diff -= disk.second;
        }

        ll sum = 0LL;
        for (int i = 1; i <= n; ++i)
            sum += a[i];

        ll ans1 = (sum + diff) / 2;
        ll ans2 = (sum - diff) / 2;

        cout << ans1 << ' ' << ans2 << '\n';
    }

    return 0;
}