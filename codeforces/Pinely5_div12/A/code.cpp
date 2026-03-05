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
        int s, x, d, n;
        cin >> s >> x >> d >> n;
        string str;
        cin >> str;

        int ans = 0;

        for (int i = 0; i < str.length(); ++i) {
            char c = str[i];
            if (c == '1') {
                s = max(0, s - d);
                ++ans;
            } else {
                if (s < x) {
                    s = max(0, s - d);
                    ++ans;
                }
            }
        }

        cout << ans << '\n';
    }

    return 0;
}