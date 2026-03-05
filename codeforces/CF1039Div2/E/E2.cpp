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

        int maxv = 0, maxv_ansl = 0, maxv_ansr = 0;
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
                    maxv_ansl = candl;
                    maxv_ansr = r;
                }
            }

            if (checked)
                lt = mid + 1;
            else
                rt = mid - 1;
        }

        int minv = 0, minv_ansl = 0, minv_ansr = 0;
        lt = 1, rt = n;
        while (lt <= rt) {
            const int mid = lt + rt >> 1;

            bool checked = false;
            vector<int> pres(n + 1, 0);
            for (int i = 1; i <= n; ++i)
                pres[i] = pres[i - 1] + (a[i] <= mid);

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
                    minv = mid;
                    minv_ansl = candl;
                    minv_ansr = r;
                }
            }

            if (checked)
                rt = mid - 1;
            else
                lt = mid + 1;
        }

        vector<pair<pair<int, int>, pair<int, int>>> ans;

        if (maxv_ansr < minv_ansr)
            swap(maxv_ansr, minv_ansr),
            swap(maxv_ansl, minv_ansl);

        priority_queue<int, vector<int>, less<int>> mysmaller;
        priority_queue<int, vector<int>, greater<int>> mygreater;

        auto add = [&mysmaller, &mygreater](int x) {
            if (mysmaller.empty() || x <= mysmaller.top())
                mysmaller.push(x);
            else
                mygreater.push(x);

            while (mygreater.size() > mysmaller.size())
                mysmaller.push(mygreater.top()),
                mygreater.pop();
            while (mysmaller.size() > mygreater.size() + 1)
                mygreater.push(mysmaller.top()),
                mysmaller.pop();
        };

        auto record = [&mysmaller, &mygreater, &ans](int l, int r) {
            const int cand = mysmaller.top();
            if (mysmaller.size() + mygreater.size() & 1)
                ans.push_back(make_pair(make_pair(cand, cand), make_pair(l, r)));
            else
                ans.push_back(make_pair(make_pair(cand, mygreater.top()), make_pair(l, r)));
        };

        for (int i = minv_ansl; i <= minv_ansr; ++i)
            add(a[i]);

        record(minv_ansl, minv_ansr);
        for (int i = minv_ansr + 1; i <= maxv_ansr; ++i) {
            add(a[i]);
            record(minv_ansl, i);
        }

        while (!mysmaller.empty())
            mysmaller.pop();
        while (!mygreater.empty())
            mygreater.pop();

        const int first_l = max(minv_ansl, maxv_ansl);
        const int second_l = min(minv_ansl, maxv_ansl);
        for (int i = max(minv_ansl, maxv_ansl); i <= maxv_ansr; ++i)
            add(a[i]);
        record(first_l, maxv_ansr);
        for (int i = first_l - 1; i >= second_l; --i) {
            add(a[i]);
            record(i, maxv_ansr);
        }

        // assert(ans.size() == maxv - minv + 1);
        cout << maxv - minv + 1 << '\n';
        sort(ans.begin(), ans.end());
        int mx = 0;
        for (auto p : ans) {
            const int val_low = p.first.first, val_hig = p.first.second;
            const int l = p.second.first, r = p.second.second;
            for (int i = max(mx + 1, val_low); i <= val_hig; ++i)
                cout << i << ' ' << l << ' ' << r << '\n';
            mx = max(mx, val_hig);
        }
    }

    return 0;
}