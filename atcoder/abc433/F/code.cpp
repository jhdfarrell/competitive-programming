// #include <bits/stdc++.h>
#include <algorithm>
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
#define mp make_pair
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

constexpr int maxn = 1000010 * 2;

int pow2[maxn], pow2_r[maxn], prod[maxn];

inline ll ch(ll a, ll b) {
    if (a < b) return 0LL;
    return prod[a] * rev(prod[b]) % mod * rev(prod[a - b]) % mod;
}

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    pow2[0] = 1;
    rep(i, 1, maxn - 1)
        pow2[i] = pow2[i - 1] * 2 % mod;
    pow2_r[0] = 1;
    const int rev_2 = fstpow(2, mod - 2);
    rep(i, 1, maxn - 1)
        pow2_r[i] = pow2_r[i - 1] * (ll)rev_2 % mod;
    prod[0] = 1LL;
    rep(i, 1, maxn - 1)
        prod[i] = prod[i - 1] * i % mod;

    string str;
    cin >> str;
    const int n = str.length();
    str = " " + str;
    rep(i, 1, n) str[i] -= '0';

    ll ans = 0LL;

    vector<string> larger(10, " ");

    rep(i, 1, n) {
        larger[str[i]].push_back(str[i]);
        if (str[i] < 9)
            larger[str[i] + 1].push_back(str[i]);
    }

    rep(large, 1, 9) {
        const int m = larger[large].size() - 1;

        ll cont = 0LL;

        const char smaller_char = large - 1, bigger_char = large;

        vector<int> f(m + 1, 0), g(m + 1, 0);
        rep(i, 1, m) f[i] = f[i - 1] + (larger[large][i] == smaller_char), g[i] = g[i - 1] + (larger[large][i] == bigger_char);

        int lst2 = 0;
        rep(i, 1, m) {
            if (larger[large][i] == bigger_char) {
                rep(k, 1, m) {
                    ans += ch(g[m] - g[i], k - 1) * ch(f[i], k) % mod;
                    ans %= mod;
                }
            }
        }

        ans += cont;
        ans %= mod;
    }

    cout << (ans % mod + mod) % mod << '\n';

    return 0;
}