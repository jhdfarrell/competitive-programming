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
#define int ll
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
// int supermod(int x) {
//     return (x >= mod ? x % mod : x < 0 ? x % mod + mod : x);
// }
ll supermod(ll x) {
    return (x >= mod ? x % mod : x < 0LL ? x % mod + mod : x);
}

constexpr int maxn = 210;

int prod[maxn];

int ch(int n, int m) {
    if (m < 0 || m > n)
        return 0;
    return prod[n] * (ll)rev(prod[m]) % mod * rev(prod[n - m]) % mod;
}

#define fi first
#define se second

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    prod[0] = 1;
    rep(i, 1, maxn - 1)
        prod[i] = prod[i - 1] * i % mod;

    int T; cin >> T;
    while (T--) {
        int n;
        cin >> n;
        string s;
        cin >> s;
        s = " " + s;

        vector<vector<pair<int, int>>> f_ways(n + 1, vector<pair<int, int>>(n + 1, make_pair(0, 0)));
        f_ways[0][0].fi = 1;
        rep(i, 1, n) {
            rep(k, 0, n) {
                f_ways[i][k] = f_ways[i - 1][k];
                if (k > 0 && s[i] == '(')
                    f_ways[i][k].fi += f_ways[i - 1][k - 1].fi,
                    f_ways[i][k].se += f_ways[i - 1][k - 1].se;
                if (k < n && s[i] == ')')
                    f_ways[i][k].se += f_ways[i - 1][k + 1].fi + f_ways[i - 1][k + 1].se;
                f_ways[i][k].fi %= mod, f_ways[i][k].se %= mod;
            }
        }

        vector<vector<pair<int, int>>> f_sums(n + 1, vector<pair<int, int>>(n + 1, make_pair(0, 0)));
        f_sums[0][0].fi = 0;
        rep(i, 1, n) {
            rep(k, 0, n) {
                f_sums[i][k] = f_sums[i - 1][k];
                if (k > 0 && s[i] == '(')
                    f_sums[i][k].fi += f_sums[i - 1][k - 1].fi + f_ways[i - 1][k - 1].fi,
                    f_sums[i][k].se += f_sums[i - 1][k - 1].se + f_ways[i - 1][k - 1].se;
                if (k < n && s[i] == ')')
                    f_sums[i][k].se += f_sums[i - 1][k + 1].fi + f_sums[i - 1][k + 1].se + f_ways[i - 1][k + 1].fi + f_ways[i - 1][k + 1].se;
                f_sums[i][k].fi %= mod, f_sums[i][k].se %= mod;
            }
        }

        // idx, cnt_) - cnt_(, allows[ cnt_)-cnt_( ]
        vector<vector<vector<int>>> g_ways(n + 2, vector<vector<int>>(n + 1, vector<int>(n + 1, 0)));
        rep(j, 0, n)
            g_ways[n + 1][0][j] = 1;
        per(i, n, 1) {
            rep(k, 0, n) {
                rep(j, 0, n) {
                    g_ways[i][k][j] = g_ways[i + 1][k][j];
                    if (k > 0 && k <= j && s[i] == ')')
                        g_ways[i][k][j] += g_ways[i + 1][k - 1][j];
                    if (k < n && s[i] == '(')
                        g_ways[i][k][j] += g_ways[i + 1][k + 1][j];
                    g_ways[i][k][j] %= mod;
                }
            }
        }

        // idx, cnt_) - cnt_(, allows[ cnt_)-cnt_( ]
        vector<vector<vector<int>>> g_sums(n + 2, vector<vector<int>>(n + 1, vector<int>(n + 1, 0)));
        rep(j, 0, n)
            g_sums[n + 1][0][j] = 0;
        per(i, n, 1) {
            rep(k, 0, n) {
                rep(j, 0, n) {
                    g_sums[i][k][j] = g_sums[i + 1][k][j];
                    if (k > 0 && k <= j && s[i] == ')')
                        g_sums[i][k][j] += g_sums[i + 1][k - 1][j] + g_ways[i + 1][k - 1][j];
                    if (k < n && s[i] == '(')
                        g_sums[i][k][j] += g_sums[i + 1][k + 1][j] + g_ways[i + 1][k + 1][j];
                    g_sums[i][k][j] %= mod;
                }
            }
        }

        ll ans = 0LL;

        vector<int> cntR(n + 2, 0);
        per(i, n, 1)
            cntR[i] = cntR[i + 1] + (s[i] == ')');

        rep(i, 1, n - 2) {
            if (s[i] == '(')
                continue;

            rep(j, i + 1, n) {
                if (s[j] == ')')
                    continue;

                rep(k, 1, i - 1) {
                    const int C = (g_ways[j + 1][k][k] - ch(cntR[j + 1], k));
                    const int cont = (f_sums[i - 1][k].fi + f_sums[i - 1][k].se) % mod * C % mod;
                    ans = (ans + cont) % mod;
                }

                rep(k, 1, i - 1) {
                    const int C = (f_ways[i - 1][k].fi + f_ways[i - 1][k].se) % mod;
                    const int cont = (g_sums[j + 1][k][k] - (ll)k * ch(cntR[j + 1], k) % mod) * C % mod;
                    ans = (ans + cont) % mod;
                }
            }
        }

        ans = (ans % mod + mod) % mod;
        cout << ans << '\n';
    }

    return 0;
}