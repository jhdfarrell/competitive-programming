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
        int n, k;
        cin >> n >> k;
        vector<int> a(n + 1, 0);
        for (int i = 1; i <= n; ++i)
            cin >> a[i];

        int ans = 0;
        vector<int> pres(n + 1, 0);
        for (int i = 1; i <= n; ++i)
            ans += a[i],
            pres[i] = pres[i - 1] + a[i];

        sort(a.begin() + 1, a.end());
        for (int r = n, sum = 0; r >= 3; --r) {
            const int max_dye = min(k, r);
            const int cont = a[r - 1] * max_dye + pres[n] - pres[max_dye] - a[r] + a[r - 1];
            ans = max(ans, cont);

            sum += a[r];
        }

        cout << ans << '\n';
    }

    return 0;
}