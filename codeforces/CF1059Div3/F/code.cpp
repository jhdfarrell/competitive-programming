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

constexpr int mod = 1000000007;
inline int mmod(const int x) { return x < mod ? x >= 0 ? x : x + mod >= 0 ? x + mod : (x % mod + mod) % mod : x - mod < mod ? x - mod : x % mod; }
inline ll mmod(const ll x) { return x < mod ? x >= 0 ? x : x + mod >= 0 ? x + mod : (x % mod + mod) % mod : x - mod < mod ? x - mod : x % mod; }

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int T; cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        struct Interval {
            int l, r;
        };
        vector<Interval> intervs(m + 1);
        rep(i, 1, m)
            cin >> intervs[i].l >> intervs[i].r;

        vector<int> as_l(n + 1, 0), as_r(n + 1, 0), covered(n + 1, 0);
        rep(i, 1, m) {
            ++as_l[intervs[i].l], ++as_r[intervs[i].r];
            rep(j, intervs[i].l, intervs[i].r)
                ++covered[j];
        }

        int m_cover = 0;
        rep(i, 1, n)
            if (covered[i] == m)
                m_cover = i;
        if (m_cover != 0) {
            for (int i = 1, cnt = 1; i <= n; ++i) {
                if (i != m_cover)
                    cout << cnt++ << ' ';
                else
                    cout << 0 << ' ';
            }
            cout << '\n';
            continue;
        }

        int zero_cover = 0;
        rep(i, 1, n)
            if (covered[i] == 0)
                zero_cover = i;
        if (zero_cover != 0) {
            for (int i = 1, cnt = 1; i <= n; ++i) {
                if (i != zero_cover)
                    cout << cnt++ << ' ';
                else
                    cout << 0 << ' ';
            }
            cout << '\n';
            continue;
        }

        int never_as_l = 0, never_as_r = 0;
        rep(i, 1, n)
            if (as_l[i] == 0)
                never_as_l = i;
            else if (as_r[i] == 0)
                never_as_r = i;
        if (never_as_l > 0) {
            for (int i = 1, cnt = 2; i <= n; ++i) {
                if (i == never_as_l - 1)
                    cout << 1 << ' ';
                else if (i == never_as_l)
                    cout << 0 << ' ';
                else
                    cout << cnt++ << ' ';
            }
            cout << '\n';
            continue;
        } else if (never_as_r > 0) {
            for (int i = 1, cnt = 2; i <= n; ++i) {
                if (i == never_as_r + 1)
                    cout << 1 << ' ';
                else if (i == never_as_r)
                    cout << 0 << ' ';
                else
                    cout << cnt++ << ' ';
            }
            cout << '\n';
            continue;
        }

        cout << 0 << ' ';
        rep(i, 2, n - 1)
            cout << i << ' ';
        cout << 1 << ' ' << '\n';
    }

    return 0;
}