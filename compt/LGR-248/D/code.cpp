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
#include <string>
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

constexpr int maxn = 1000010, maxm = 1010;

int n, m;
vector<int> s, t, f1, f2, f3;

inline int rotate(const vector<int>& f, int k, int x) {
    return (f[(x + m - k) % m] + k) % m;
}

bool check(int k1, int k2, int k3) {
    for (int i = 1; i <= n; ++i) {
        const int t_i = rotate(f3, k3, rotate(f2, k2, rotate(f1, k1, s[i])));
        if (t_i != t[i])
            return false;
        k1 = (k1 + 1) % m;
        if (i % m == 0)
            k2 = (k2 + 1) % m;
        if (i % (m * m) == 0)
            k3 = (k3 + 1) % m;
    }
    return true;
}

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    cin >> n >> m;
    s.resize(n + 1, 0), t.resize(n + 1, 0);
    f1.resize(m, 0), f2.resize(m, 0), f3.resize(m, 0);
    rep(i, 1, n) cin >> s[i];
    rep(i, 1, n) cin >> t[i];
    rep(i, 0, m - 1) cin >> f1[i];
    rep(i, 0, m - 1) cin >> f2[i];
    rep(i, 0, m - 1) cin >> f3[i];

    int k1 = 0, k2 = 1;
    rep(i, 1, n) {
        int x = rotate(f2, k2, rotate(f1, k1, s[i]));
        cout << x << ": " << rotate(f3, 0, x) << ' ' << rotate(f3, 1, x) << ' ' << rotate(f3, 2, x) << '\n';
    }


    int cnt = 0;
    for (int k1 = 0; k1 < m; ++k1) {
        for (int k2 = 0; k2 < m; ++k2) {
            for (int k3 = 0; k3 < m; ++k3) {
                if (check(k1, k2, k3)) {
                    cout << k1 << ' ' << k2 << ' ' << k3 << '\n';
                    ++cnt;
                }
                if (cnt == 1000000)
                    break;
            }
            if (cnt == 1000000)
                break;
        }
        if (cnt == 1000000)
            break;
    }

    return 0;
}