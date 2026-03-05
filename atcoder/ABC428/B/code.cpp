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

    int n, k;
    string s;
    cin >> n >> k >> s;
    s = " " + s;

    auto count = [&n, &k, &s](const string t) {
        int cnt = 0;
        for (int i = 1; i <= n; ++i)
            cnt += (s.substr(i, t.length()) == t);
        return cnt;
    };

    int mx = 0;
    for (int i = 1; i <= n - k + 1; ++i) {
        const string t = s.substr(i, k);
        const int occ = count(t);
        mx = max(mx, occ);
    }

    cout << mx << '\n';

    map<string, bool> mp;

    vector<string> ans;

    for (int i = 1; i <= n - k + 1; ++i) {
        const string t = s.substr(i, k);
        const int occ = count(t);
        if (occ == mx && !mp[t]) {
            mp[t] = true;
            ans.push_back(t);
        }
    }

    sort(ans.begin(), ans.end());
    for (string t : ans)
        cout << t << ' ';

    return 0;
}