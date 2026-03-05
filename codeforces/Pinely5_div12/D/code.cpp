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
// #define int ll
#define mp make_pair
#define pii pair<int, int>
#define fi first
#define se second
#define veci vector<int>
#define rep(i, l, r) for (int (i) = (l); (i) <= (r); ++(i))
#define per(i, r, l) for (int (i) = (r); (i) >= (l); --(i))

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

struct TreeArr {
    vector<int> arr;
    int n;
    TreeArr(int n) : n(n) {
        arr.resize(n + 1, 0);
    }
    constexpr int lowbit(int x) { return x & -x; }
    void add(int x, int d) {
        for (; x <= n; x += lowbit(x))
            arr[x] = max(arr[x], d);
    }
    int ask(int x) {
        int rtn = 0;
        for (; x; x -= lowbit(x))
            rtn = max(rtn, arr[x]);
        return rtn;
    }
};

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int T; cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<int> a(n + 1, 0);
        for (int i = 1; i <= n; ++i) {
            cin >> a[i];
        }

        vector<pii> b(n + 1, mp(0, 0));
        rep(i, 1, n)
            b[i] = mp(a[i], i);
        sort(b.begin() + 1, b.end(), [](auto a, auto b) { return a.fi != b.fi ? a.fi < b.fi : a.se > b.se; });

        int ans = 0;

        int mx = 0;
        vector<int> dp(n + 1, 0);
        TreeArr tree(n + 1);
        for (int i = 1, j = 0; i <= n; ++i) {
            while (j < i && b[j + 1].fi < b[i].fi - 1)
                mx = max(mx, dp[++j]);
            const int asked = tree.ask(n - b[i].se + 1);
            // cerr << "s: " << i << ' ' << asked << ' ' << mx << '\n';
            dp[i] = max(mx, asked) + 1;
            ans = max(ans, dp[i]);
            tree.add(n - b[i].se + 1, dp[i]);
        }

        cout << n - ans << '\n';
    }

    return 0;
}