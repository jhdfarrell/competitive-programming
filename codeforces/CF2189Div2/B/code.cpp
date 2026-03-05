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

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int T; cin >> T;
    while (T--) {
        int n;
        ll x;
        cin >> n >> x;

        struct Jump {
            int a, b, c;
            ll dist;
            constexpr bool operator<(const Jump& oth) const {
                return dist > oth.dist;
            }
        };
        vector<Jump> jumps(n + 1);

        rep(i, 1, n) {
            int a, b, c;
            cin >> a >> b >> c;
            const ll dist = (ll)a * b - c;
            jumps[i] = Jump({ a, b, c });
            jumps[i].dist = dist;
        }

        sort(jumps.begin() + 1, jumps.begin() + n + 1);

        ll cur = 0LL;
        rep(i, 1, n) {
            cur += jumps[i].a * (ll)(jumps[i].b - 1);
        }
        if (cur >= x) {
            cout << "0\n";
            continue;
        }

        if (jumps[1].dist <= 0) {
            cout << "-1\n";
            continue;
        }

        cout << (x - cur + jumps[1].dist - 1) / (jumps[1].dist) << '\n';
    }

    return 0;
}




