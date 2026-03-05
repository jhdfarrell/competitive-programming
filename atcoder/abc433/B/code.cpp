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

    int n;
    cin >> n;
    vector<int> a(n, 0);
    rep(i, 0, n - 1) cin >> a[i];

    vector<pair<int, int>> b;
    b.reserve(n);
    rep(i, 0, n - 1) {
        if (!i || b[0].se <= a[i]) {
            cout << "-1\n";
        } else {
            int lt = 0, rt = b.size() - 1;
            while (lt <= rt) {
                const int mid = lt + rt >> 1;
                if (b[mid].se > a[i])
                    lt = mid + 1;
                else
                    rt = mid - 1;
            }
            cout << b[lt - 1].fi + 1 << '\n';
        }
        while (!b.empty() && b.back().se < a[i]) {
            b.pop_back();
        }
        b.emplace_back(i, a[i]);
    }

    return 0;
}