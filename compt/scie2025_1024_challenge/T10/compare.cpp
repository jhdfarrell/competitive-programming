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

constexpr int mod = 1000000007, inf = 0x7fffffff;
inline int mmod(const int x) {
    return x < mod ? x >= 0 ? x : x + mod >= 0 ? x + mod : (x % mod + mod) % mod : x - mod < mod ? x - mod : x % mod;
}

int dfs(bool yin, int d, int lst) {
    if (yin && d < 0)
        return inf + 4;
    if (!yin && d < 0)
        return -inf - 4;
    int rtn = (yin ? -inf : inf);
    if (yin) {
        rtn = max(rtn, dfs(0, d - 3, 0) + 0);
        rtn = max(rtn, dfs(0, d - 3 + 2 * (lst == 4), 1) + 1);
        rtn = max(rtn, dfs(0, d - 3, 2) + 2);
        rtn = max(rtn, dfs(0, d - 3 + (lst == 1), 4) + 4);
    } else {
        rtn = min(rtn, dfs(1, d - 5, 0) + 0);
        rtn = min(rtn, dfs(1, d - 5 + (lst == 4), 1) + 1);
        rtn = min(rtn, dfs(1, d - 5, 2) + 2);
        rtn = min(rtn, dfs(1, d - 5 + 2 * (lst == 1 || lst == 2), 4) + 4);
    }
    if (rtn == -inf || rtn == inf)
        rtn = 0;
    return rtn;
}

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    dfs(1, 7, 0);

    for (int i = 1; i <= 100; ++i) {
        if (i % 8 == 0)
            cout << '\n';
        cout << i << "\t\t" << dfs(1, i, 0) << '\n';
    }

    return 0;
}