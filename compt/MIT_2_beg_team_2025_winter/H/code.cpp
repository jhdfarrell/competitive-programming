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

constexpr int maxn = 26;

int n;
struct Pt {
    int x, y;
} pts[maxn];

ll sqr(ll x) { return x * x; }

ll dist(int a, int b) {
    return sqr(pts[a].x - pts[b].x) + sqr(pts[a].y - pts[b].y);
}

bool check(int st) {
    for (int i = 1; i <= n; ++i) {
        if (st >> i - 1 & 1) {
            for (int j = 1; j <= n; ++j) {
                if (!(st >> j - 1 & 1) || i == j)
                    continue;
                if (dist(i, j) <= dist(i, 0))
                    return false;
            }
        }
    }
    return true;
}

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    cin >> n;
    rep(i, 1, n) {
        int x, y;
        cin >> x >> y;
        pts[i].x = x, pts[i].y = y;
    }

    int ans = 0;

    for (int st = 1; st < (1LL << n); ++st) {
        if (check(st))
            ++ans;
    }

    cout << ans << '\n';

    return 0;
}