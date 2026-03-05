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
        auto sw = [&n](int x) {
            cout << "swap " << x << endl;
        };
        auto th = [&n](int x) {
            int rtn;
            cout << "throw " << x << endl;
            cin >> rtn;
            return rtn;
        };

        vector<int> a(n + 1, 0);

        int p1, p2;
        a[n - 1] = th(n - 1);
        p1 = a[n - 1], p2 = 1;

        for (int i = n - 2; i >= 2; --i) {
            if (p1 == p2) {
                const int ask1 = th(i - 1);
                if (ask1 == p1 + 1) {
                    a[i - 1] = 2;
                } else {
                    a[i - 1] = 1;
                }
                p2 = p1;
                p1 = ask1;
                sw(i - 1);

                const int ask2 = th(i - 1);
                if (ask2 == p1 + 1) {
                    a[i] = 1;
                } else {
                    a[i] = 2;
                }
                p2 = p1;
                p1 = ask2;

                --i;
            } else {
                const int ask1 = th(i);
                if (ask1 == p1 + 1) {
                    a[i] = 1;
                } else {
                    a[i] = 2;
                }
                p2 = p1;
                p1 = ask1;
            }
        }

        if (a[1] == 0) {
            if (p1 == p2)
                sw(2);

        }
    }

    return 0;
}