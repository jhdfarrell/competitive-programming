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

int abs(int x) {
    return x < 0 ? -x : x;
}

void dfs(int i, int n, vector<int>& a, int& cnt, int cur = 0, int val = 1) {
    if (i > n) {
        if (val > 0)
            cnt = min(cnt, cur);
        return;
    }
    for (int j = a[i]; j <= 1; ++j) {
        dfs(i + 1, n, a, cnt, cur + j - a[i], val * j);
    }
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

        int cnt = 0x7fffffff;
        dfs(1, n, a, cnt);

        cout << cnt << '\n';
    }

    return 0;
}