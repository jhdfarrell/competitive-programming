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
        int x, y, z;
        cin >> x >> y >> z;

        const int b = (x | y);
        int a = x, c = y;
        for (int k = 30; k >= 0; --k) {
            if (!((a & c) >> k & 1) && (z >> k & 1)) {
                a |= 1 << k;
                c |= 1 << k;
            }
        }

        const bool ans = ((a & b) == x && (b & c) == y && (a & c) == z);
        cout << (ans ? "yes\n" : "no\n");
    }

    return 0;
}