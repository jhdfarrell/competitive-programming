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
        string str;
        cin >> str;
        str = " " + str;

        bool feasible = true;
        vector<int> p(n + 1, 0);

        vector<pair<int, int>> block0;
        for (int i = 1; i <= n; ++i) {
            if (str[i] == '0') {
                if (block0.empty() || block0.back().second < i - 1) {
                    block0.push_back(make_pair(i, i));
                } else {
                    (--block0.end())->second += 1;
                }
            }
        }

        for (int i = 0; i < block0.size(); ++i) {
            if (block0[i].second == block0[i].first) {
                feasible = false;
                break;
            }
        }

        if (feasible) {
            for (int i = 1; i <= n; ++i)
                p[i] = i;
            for (int i = 0; i < block0.size(); ++i) {
                const int l = block0[i].first, r = block0[i].second;
                for (int j = l; j <= r; ++j) {
                    if (j == l)
                        p[j] = r;
                    else
                        p[j] = j - 1;
                }
            }

            cout << "yes\n";
            for (int i = 1; i <= n; ++i)
                cout << p[i] << ' ';
            cout << '\n';
        } else {
            cout << "no\n";
        }
    }

    return 0;
}