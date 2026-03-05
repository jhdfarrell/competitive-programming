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

ll gcd(ll a, ll b) {
    return !b ? a : gcd(b, a % b);
}

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int T; cin >> T;
    while (T--) {
        int n;
        cin >> n;
        // vector<int> a(n + 1, 0);
        // rep(i, 1, n) cin >> a[i];

        auto ask = [](int a, int b) {
            cout << "? " << a << ' ' << b << endl;
            ll res;
            cin >> res;
            return res;
        };

        vector<int> a(n + 1, 0);
        for (int i = 1; i + 2 <= n; i += 3) {
            const ll pab = ask(i, i + 1);
            const ll pac = ask(i, i + 2);
            a[i] = gcd(pab, pac);
            a[i + 1] = pab / a[i];
            a[i + 2] = pac / a[i];
        }

        for (int i = n / 3 * 3 + 1; i <= n; ++i) {
            const ll p = ask(1, i);
            a[i] = p / a[1];
        }

        cout << "! ";
        rep(i, 1, n)
            cout << a[i] << ' ';
        cout << endl;
    }

    return 0;
}