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

    int n;
    cin >> n;
    vector<vector<int>> mp(n, vector<int>(n, 0));

    auto mod = [&n](int x) {
        return (x % n + n) % n;
    };

    pair<int, int> lst = make_pair(0, n / 2);
    mp[lst.fi][lst.se] = 1;
    rep(i, 1, n * n - 1) {
        const int k = mp[lst.fi][lst.se];
        const int nw_r = mod(lst.fi - 1), nw_c = mod(lst.se + 1);
        if (!mp[nw_r][nw_c])
            mp[nw_r][nw_c] = k + 1,
            lst = make_pair(nw_r, nw_c);
        else
            mp[mod(lst.fi + 1)][mod(lst.se)] = k + 1,
            lst = make_pair(mod(lst.fi + 1), mod(lst.se));
    }

    rep(i, 0, n - 1) {
        rep(j, 0, n - 1)
            cout << mp[i][j] << ' ';
        cout << '\n';
    }

    return 0;
}