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
        int n, k;
        cin >> n >> k;
        string str;
        cin >> str;
        vector<int> a(n + 1, 0);
        for (int i = 1; i <= n; ++i)
            a[i] = str[i - 1] - '0';

        int ans = 0;

        for (int i = 1; i <= n; ++i) {
            if (a[i] == 0)
                continue;
            bool have = false;
            for (int j = max(i - k + 1, 1LL); j < i; ++j)
                have |= (a[j] == 1);
            if (!have)
                ans += 1;
        }

        cout << ans << '\n';
    }

    return 0;
}