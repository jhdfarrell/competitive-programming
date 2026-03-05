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
        string pots;
        cin >> n;
        cin >> pots;
        vector<int> empty(n + 1, 0);
        for (int i = 1; i <= n; ++i)
            empty[i] = (pots[i - 1] == '0');

        vector<int> can(n + 1, 0);
        can[1] = empty[1];
        can[n] = empty[n];
        for (int i = 2; i <= n; ++i) {
            if (empty[i - 1] && empty[i]) {
                can[i - 1] = 1;
                can[i] = 1;
            }
        }

        bool ans = true;

        for (int i = 2; i < n; ++i) {
            if (empty[i] && !can[i]) {
                if (i < n - 1 && empty[i + 2]) {
                    can[i] = 2;
                    if (i > 2 && empty[i - 2] && can[i - 2] != 2)
                        can[i + 2] = 1;
                    else
                        can[i + 2] = 2;
                } else if (i > 2 && empty[i - 2] && can[i - 2] != 2) {
                    can[i] = 2;
                } else {
                    ans = false;
                }
            }
        }

        cout << (ans ? "YES" : "NO") << '\n';
    }

    return 0;
}