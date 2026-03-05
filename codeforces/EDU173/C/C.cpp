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

inline int binarySearchRt(int lt, int rt, function<bool(int)> &&check) {
    while (lt <= rt) {
        const int mid = lt + rt >> 1;
        if (check(mid)) lt = mid + 1;
        else rt = mid - 1;
    }
    return lt - 1;
}

inline int binarySearchLt(int lt, int rt, function<bool(int)> &&check) {
    while (lt <= rt) {
        const int mid = lt + rt >> 1;
        if (check(mid)) rt = mid - 1;
        else lt = mid + 1;
    }
    return rt + 1;
}

constexpr int inf = 0x3f3f3f3f;

signed main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    #endif

    int T; cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<int> a(n + 5, 0);
        for (int i = 1; i <= n; ++i)
            cin >> a[i];
        vector<int> pres(n + 5, 0);
        for (int i = 1; i <= n + 1; ++i)
            pres[i] = pres[i - 1] + a[i];
        int spec = 1;
        for (int i = 1; i <= n; ++i)
            if (a[i] != -1 && a[i] != 1)
                spec = i;
        unordered_map<int, bool> ex;
        vector<int> prints;
        auto add = [&ex, &prints](const int x) {
            if (!ex[x]) {
                prints.push_back(x);
                ex[x] = true;
            }
        };
        auto calcZone = [n, a, pres, &add](const int L, const int R, const int offset) {
            int mn = offset, mx = offset;
            pair<int, int> rtn;
            for (int i = L; i <= R; ++i) {
                mn = min(mn, pres[i]);
                mx = max(mx, pres[i]);
                rtn.first = min(rtn.first, pres[i] - mx);
                rtn.second = max(rtn.second, pres[i] - mn);
            }
            for (int x = rtn.first; x <= rtn.second; ++x)
                add(x);
        };
        calcZone(1, spec - 1, 0), calcZone(spec + 1, n, pres[spec]);
        int mn_lft, mx_lft, mn_rig, mx_rig;
        mn_lft = mx_lft = 0;
        mn_rig = mx_rig = 0;
        for (int i = spec - 1; i >= 0; --i)
            mn_lft = min(mn_lft, pres[spec - 1] - pres[i]),
            mx_lft = max(mx_lft, pres[spec - 1] - pres[i]);
        for (int i = spec + 1; i <= n; ++i)
            mn_rig = min(mn_rig, pres[i] - pres[spec]),
            mx_rig = max(mx_rig, pres[i] - pres[spec]);
        for (int x = mn_lft + mn_rig; x <= mx_lft + mx_rig; ++x)
            add(a[spec] + x);
        sort(prints.begin(), prints.end());
        cout << prints.size() << '\n';
        for (int x : prints) cout << x << ' ';
        cout << '\n';
    }
    
    return 0;
}