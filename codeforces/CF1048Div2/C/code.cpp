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
        ll x;
        cin >> n >> x;

        vector<int> steps;

        ll y = (1LL << n + 1) - x;
        while (x != y) {
            if (x < y) {
                y -= x;
                x <<= 1LL;
                steps.push_back(1);
            } else {
                x -= y;
                y <<= 1LL;
                steps.push_back(2);
            }
        }

        cout << steps.size() << '\n';
        for (int i = steps.size() - 1; i >= 0; --i)
            cout << steps[i] << ' ';
        cout << '\n';
    }

    return 0;
}