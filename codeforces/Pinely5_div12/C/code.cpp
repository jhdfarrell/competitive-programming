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
        int n, x;
        cin >> n >> x;
        vector<int> a(n + 1, 0);
        for (int i = 1; i <= n; ++i)
            cin >> a[i];

        sort(a.begin() + 1, a.end());
        ll sum = 0LL;
        ll bonus = 0LL;
        vector<int> ans;
        for (int p = 1, q = n; p <= q; ) {
            while (p <= q && (sum + a[p]) / x == sum / x) {
                ans.push_back(a[p]);
                sum += a[p];
                ++p;
            }
            if (p > q)
                break;
            ans.push_back(a[q]);
            sum += a[q];
            bonus += a[q];
            --q;
        }

        cout << bonus << '\n';
        for (int a : ans)
            cout << a << ' ';
        cout << '\n';
    }

    return 0;
}