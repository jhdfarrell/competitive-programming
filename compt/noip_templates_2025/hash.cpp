// #include <bits/stdc++.h>
#include <algorithm>
#include <iostream>
#include <iomanip>
#include <cstring>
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
#define mp make_pair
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
ll supermod(ll x) {
    return (x >= mod ? x % mod : x < 0LL ? x % mod + mod : x);
}

constexpr int maxn = 10010;

int n;
string strs[maxn];

constexpr int n_mod = 4, max_mod = 10000007;
constexpr int mods[] = { 10000007, 10000003, 9999997, 10000003 };
constexpr int tms[] = { 101, 107, 103, 91 };

constexpr int calc(const char c) { return c >= '0' && c <= '9' ? c - '0' + 1 : (c >= 'A' && c <= 'Z' ? c - 'A' + 1 + 10 : c - 'a' + 1 + 36); }

bool vis[n_mod][max_mod];

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    cin >> n;
    int ans = 0;
    rep(i, 1, n) {
        cin >> strs[i];
        int hs[4] = { };
        const int m = strs[i].length();
        rep(j, 0, m - 1) {
            const int val = calc(strs[i][j]);
            rep(k, 0, n_mod - 1)
                hs[k] = ((ll)hs[k] * tms[k] + val) % mods[k];
        }

        bool one = false;
        rep(k, 0, n_mod - 1)
            one |= !vis[k][hs[k]],
            vis[k][hs[k]] = true;
        if (one)
            ++ans;
    }
    cout << ans << '\n';

    return 0;
}