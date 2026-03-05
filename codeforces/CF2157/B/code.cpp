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

    int T; cin >> T;
    while (T--) {
        int n, x, y;
        cin >> n >> x >> y;
        string s; cin >> s; s = " " + s;

        if (x < 0) x = -x;
        if (y < 0) y = -y;

        if (x > n || y > n) {
            cout << "no\n";
            continue;
        } else if (x == 0 || y == 0) {
            cout << "yes\n";
            continue;
        }

        bool ans = false;

        per(i, n, 1) {
            const char c = s[i];
            if (c == '8') {
                x -= 1, y -= 1;
            } else {
                if (x >= y)
                    x -= 1;
                else
                    y -= 1;
            }
            // if (x == 0 || y == 0)
            //     ans = true;
            x = max(x, 0), y = max(y, 0);
        }
        ans = (x == 0 && y == 0);

        cout << (ans ? "yes" : "no") << '\n';
    }

    return 0;
}