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
        int n, m;
        cin >> n >> m;
        vector<int> lns(n + 1, 0);
        vector<vector<int>> S(n + 1, vector<int>());
        for (int i = 1; i <= n; ++i) {
            cin >> lns[i];
            S[i].resize(lns[i] + 1, 0);
            for (int j = 1; j <= lns[i]; ++j)
                cin >> S[i][j];
        }

        vector<vector<int>> in_which(m + 1, vector<int>());
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= lns[i]; ++j)
                in_which[S[i][j]].push_back(i);

        bool ans = true;

        for (int i = 1; i <= m; ++i)
            if (in_which[i].empty())
                ans = false;

        if (ans) {
            vector<int> free;
            for (int i = 1; i <= n; ++i) {
                bool is_free = true;
                for (int j = 1; j <= lns[i]; ++j)
                    is_free &= (in_which[S[i][j]].size() >= 2);
                if (is_free)
                    free.push_back(i);
            }

            ans = (free.size() >= 2);
        }

        cout << (ans ? "yes" : "no") << '\n';
    }

    return 0;
}