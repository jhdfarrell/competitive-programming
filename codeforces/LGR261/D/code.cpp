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

constexpr int mod = 1000000007;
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
// ll supermod(ll x) {
//     return (x >= mod ? x % mod : x < 0LL ? x % mod + mod : x);
// }

constexpr int maxn = 10000010;

int prod[maxn];

int ch(int n, int c) {
    if (c < 0 || c > n || n < 0) return 0;
    return prod[n] * rev(prod[c]) % mod * rev(prod[n - c]) % mod;
}

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    prod[0] = 1;
    rep(i, 1, maxn - 1)
        prod[i] = prod[i - 1] * i % mod;

    int T; cin >> T;
    while (T--) {
        int L, I, F, E;
        cin >> L >> I >> F >> E;
        const int n = L + I + F + E;

        int ans = 0;

        if (I >= 1) {
            const int b = n - L - I;
            rep(k, b + 2, n - I + 1) {
                const int cont = ((b - 1) * ch(b - 2, F - 1) % mod * (k - b - 1) % mod * ch(n - k, I - 1) % mod);
                ans = (ans + cont) % mod;
            }
            ans = (ans) * 2LL % mod;
        }

        if (I >= 2) {
            rep(u, 0, I - 2) {
                int prod = 0;
                const int d = n - L - u;
                rep(e, d + 1, n - u) {
                    prod = (prod + ch(n - e, u)) % mod;
                }

                int cont_b = 0;
                rep(b, F + 1, d - 2) {
                    int cont_a = 0;
                    rep(a, F, b - 1)
                        cont_a = (cont_a + ch(a - 1, F - 1)) % mod;

                    int cont_c = 0;
                    rep(c, b + 1, d - 1)
                        cont_c = (cont_c + ch(c - b - 1, I - 2 - u)) % mod;

                    cont_b = (cont_b + cont_a * cont_c) % mod;
                }

                prod = prod * cont_b % mod;

                ans = (ans + prod) % mod;
            }
        }

        if (I >= 2) {
            const int d = n - L - I + 2;

            int sum_e = 0;
            rep(e, d + 1, n) {
                const int cont = ch(n - e, I - 2);
                sum_e = (sum_e + cont) % mod;
            }

            int sum_a = 0;
            rep(a, F, d - 3) {
                const int cont = ch(a - 1, F - 1) * (d - a - 2);
                sum_a = (sum_a + cont) % mod;
            }

            const int cont = sum_a * sum_e % mod;
            ans = (ans + cont) % mod;
        }

        ans = (ans % mod + mod) % mod;
        cout << ans << '\n';
    }

    return 0;
}