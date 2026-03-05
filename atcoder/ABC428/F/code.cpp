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

    int n;
    cin >> n;
    vector<int> a(n + 1, 0);
    for (int i = 1; i <= n; ++i)
        cin >> a[i];

    struct Node {
        int l, r, tp, pos;
    };
    vector<Node> p(n + 1);
    int pl = n, pr = n - 1;
    p[++pr] = (Node({ 1, n, 1, 0 }));

    int q;
    cin >> q;
    for (int iq = 1; iq <= q; ++iq) {
        int ask, v;
        cin >> ask >> v;
        if (ask == 1) {
            int x = 0;
            for (int i = pl; i <= pr; ++i) {
                if (p[i].r >= v && p[i].l <= v)
                    x = (p[i].tp == 1 ? p[i].pos : p[i].pos + a[p[i].r] - a[v]);
                if (p[i].r > v) {
                    p[i].l = v + 1;
                    break;
                } else if (p[i].r <= v) {
                    ++pl;
                }
            }
            p[--pl] = Node({ 1, v, 1, x });
        } else if (ask == 2) {
            int x = 0;
            for (int i = pl; i <= pr; ++i) {
                if (p[i].r >= v && p[i].l <= v)
                    x = (p[i].tp == 1 ? p[i].pos : p[i].pos + a[p[i].r] - a[v]);
                if (p[i].r > v) {
                    p[i].l = v + 1;
                    break;
                } else if (p[i].r <= v) {
                    ++pl;
                }
            }
            p[--pl] = Node({ 1, v, 2, x });
        } else {
            int lt = pl, rt = pr;
            while (lt <= rt) {
                const int mid = lt + rt >> 1;
                if (p[mid].pos <= v && v < p[mid].pos + a[p[mid].r])
                    rt = mid - 1;
                else
                    lt = mid + 1;
            }
            const int first_group = rt + 1;

            if (first_group > pr) {
                cout << 0 << '\n';
                continue;
            }

            lt = p[first_group].l, rt = p[first_group].r;
            while (lt <= rt) {
                const int mid = lt + rt >> 1;
                const int left_reach = (p[first_group].tp == 1 ? p[first_group].pos : p[first_group].pos + a[p[first_group].r] - a[mid]);
                const int right_reach = (p[first_group].tp == 1 ? p[first_group].pos + a[mid] : p[first_group].pos + a[p[first_group].r]);
                if (left_reach <= v && v < right_reach)
                    rt = mid - 1;
                else
                    lt = mid + 1;
            }
            const int first_line = rt + 1;

            const int ans = n - first_line + 1;
            cout << ans << '\n';
        }

        // cout << "\ndebug\n";
        // for (int i = pl; i <= pr; ++i) {
        //     cout << p[i].l << ' ' << p[i].r << ' ' << p[i].tp << ' ' << p[i].pos << '\n';
        // }
        // cout << "debug\n\n";
    }

    return 0;
}