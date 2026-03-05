// #include <bits/stdc++.h>
#include <algorithm>
#include <cstring>
#include <iostream>
#include <iomanip>
#include <set>
#include <map>
#include <unordered_map>
#include <cstdio>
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
// #define mp make_pair
#define pb push_back
#define eb emplace_back
#define fi first
#define se second
#define rep(i, l, r) for (int (i) = (l); (i) <= (r); ++(i))
#define per(i, r, l) for (int (i) = (r); (i) >= (l); --(i))

constexpr int inf_int = 0x3fffffff;
constexpr ll inf_ll = 0x3fffffffffffffffLL;

constexpr int mod = 998244353;
int fstpow(int base, int exp) {
    int rtn = 1;
    while (exp) {
        if (exp & 1)
            rtn = (ll)rtn * base % mod;
        base = (ll)base * base % mod, exp >>= 1;
    }
    return rtn;
}
int rev(int n) {
    return fstpow(n, mod - 2);
}
int supermod(int x) {
    return (x >= mod ? x % mod : x < 0 ? x % mod + mod : x);
}
ll supermod(ll x) {
    return (x >= mod ? x % mod : x < 0LL ? x % mod + mod : x);
}

int g(int a, int b) {
    return !b ? a : g(b, a % b);
}

inline int mmod(int& x) {
    if (x >= mod)
        x -= mod;
    if (x < 0)
        x += mod;
}

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    constexpr int maxm = 3000;

    vector<vector<int>> gcds(maxm + 1, vector<int>(maxm + 1, 0));
    rep(i, 1, maxm) {
        rep(j, 1, maxm) {
            gcds[i][j] = g(i, j);
        }
    }

    vector<vector<int>> nxt(maxm + 1, vector<int>());
    int cnt = 0;
    rep(i, 1, maxm) {
        rep(j, i + 1, maxm) {
            if (gcds[i][j] == j - i) {
                nxt[i].push_back(j);
                ++cnt;
            }
        }
    }

    cerr << cnt << '\n';

    int T; cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        vector<int> a(n + 1, 0);
        rep(i, 1, n)
            cin >> a[i];

        if (a[1] != 0 && a[1] != 1) {
            cout << "0\n";
            continue;
        }

        vector<vector<int>> f(n + 1, vector<int>(m + 1, 0));
        f[1][1] = 1;
        rep(i, 1, n - 1) {
            rep(j, 1, m) {
                if (f[i][j] == 0)
                    continue;

                if (a[i + 1] != 0) {
                    if (a[i + 1] > j && a[i + 1] - j == gcds[a[i + 1]][j]) {
                        f[i + 1][a[i + 1]] += f[i][j];
                        mmod(f[i + 1][a[i + 1]]);
                    }
                } else {
                    for (int k : nxt[j]) {
                        if (k > m)
                            break;
                        f[i + 1][k] += f[i][j];
                        mmod(f[i + 1][k]);
                    }
                }
            }
        }

        int ans = 0;
        rep(j, 1, m) {
            ans += f[n][j];
            mmod(ans);
        }
        ans = (ans % mod + mod) % mod;

        cout << ans << '\n';
    }

    return 0;
}


