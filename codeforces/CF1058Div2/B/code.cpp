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
        int n;
        cin >> n;
        vector<int> b(n + 1, 0);
        for (int i = 1; i <= n; ++i)
            cin >> b[i];

        vector<int> a(n + 1, 0);
        a[1] = 1;
        for (int i = 2, cnt = 1; i <= n; ++i) {
            const int ind = i - (b[i] - b[i - 1]);
            if (ind > 0)
                a[i] = a[ind];
            else
                a[i] = ++cnt;
        }

        for (int i = 1; i <= n; ++i)
            cout << a[i] << ' ';
        cout << '\n';
    }

    return 0;
}