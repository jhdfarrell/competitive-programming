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

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    string s, t;
    cin >> s >> t;
    const int n = s.length(), m = t.length();
    s = " " + s, t = " " + t;

    vector<int> f(n + 1, 0);
    rep(i, 1, m) {
        int mat = f[i - 1];
        while (mat && t[mat + 1] != t[i])
            mat = f[mat];
        if (mat) f[i] = mat + 1;
        else f[i] = (i > 1 && t[1] == t[i] ? 1 : 0);
    }

    int j = 0;
    vector<int> ans;
    rep(i, 1, n) {
        while (j && t[j + 1] != s[i])
            j = f[j];
        if (t[j + 1] == s[i])
            ++j;
        if (j == m) {
            ans.push_back(i - m + 1);
            j = f[j];
        }
    }

    for (int x : ans)
        cout << x << '\n';
    // cout << '\n';
    rep(i, 1, m)
        cout << f[i] << ' ';
    cout << '\n';

    return 0;
}