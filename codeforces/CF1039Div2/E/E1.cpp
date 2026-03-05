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

struct TreeArr {
    int n;
    vector<int> arr;
    TreeArr(int n) : n(n) {
        arr.resize(n + 1, 0);
    }
    constexpr int lowbit(int x) { return x & -x; }
    void add(int id, int x) {
        for (; id < n; id += lowbit(id))
            arr[id] += x;
    }
    int ask(int id) {
        int rtn = 0;
        for (; id; id -= lowbit(id))
            rtn += arr[id];
        return rtn;
    }
};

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

        int maxv = 0, ansl = 0, ansr = 0;

        int lt = 1, rt = n;
        while (lt <= rt) {
            const int mid = lt + rt >> 1;

            bool checked = false;
            vector<int> pres(n + 1, 0);
            for (int i = 1; i <= n; ++i)
                pres[i] = pres[i - 1] + (a[i] >= mid);

            for (int r = k, mx_odd = 0, l_odd = 1, mx_even = 0, l_even = 1; r <= n; ++r) {
                const int upd_mx = (r - k) - 2 * pres[r - k];
                if (r - k & 1) {
                    if (upd_mx > mx_odd)
                        mx_odd = upd_mx, l_odd = r - k + 1;
                } else {
                    if (upd_mx > mx_even)
                        mx_even = upd_mx, l_even = r - k + 1;
                }

                int cur, candl;
                if (r & 1) {
                    cur = 2 * pres[r] - r + max(mx_odd, mx_even - 1);
                    if (mx_odd >= mx_even - 1)
                        candl = l_odd;
                    else
                        candl = l_even;
                } else {
                    cur = 2 * pres[r] - r + max(mx_even, mx_odd - 1);
                    if (mx_odd - 1 >= mx_even)
                        candl = l_odd;
                    else
                        candl = l_even;
                }

                if (cur >= 0) {
                    checked = true;
                    maxv = mid;
                    ansl = candl;
                    ansr = r;
                }
            }

            if (checked)
                lt = mid + 1;
            else
                rt = mid - 1;
        }

        cout << maxv << ' ' << ansl << ' ' << ansr << '\n';
    }

    return 0;
}