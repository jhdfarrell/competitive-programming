// #include <bits/stdc++.h>
#include <algorithm>
#include <iostream>
#include <iomanip>
#include <set>
#include <functional>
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
        int n;
        cin >> n;
        vector<int> p(n + 1, 0);
        rep(i, 1, n)
            cin >> p[i];

        vector<int> argsort(n + 1, 0);
        int tot = 0;
        auto try_swap = [&](int a, int b) {
            if (a == b)
                return true;

            cout << "? " << a << ' ' << b << endl;
            tot += 1;
            int u, v;

            cin >> u >> v;
            // if (rand() % 2) u = a, v = b;
            // else u = n - a + 1, v = n - b + 1;

            swap(argsort[p[u]], argsort[p[v]]);
            swap(p[u], p[v]);
            if (u == a && v == b || u == b && v == a) {
                return true;
            } else {
                return false;
            }
        };

        auto swap_a = [&](int fr, int to) {
            const int a = p[fr], b = p[to], c = p[n - fr + 1], d = p[n - to + 1];
            while (!(p[fr] == b && p[to] == a))
                try_swap(fr, to);
        };

        auto swap_b = [&](int fr, int to) {
            const int a = p[fr], b = p[to], c = p[n - fr + 1], d = p[n - to + 1];
            while (!(p[fr] == b && p[to] == a && p[n - fr + 1] == c && p[n - to + 1] == d))
                try_swap(fr, to);
        };

        rep(i, 1, n) argsort[p[i]] = i;

        auto sorted = [&](int pos) -> bool {
            return p[pos] == pos;
        };

        while (argsort[n / 2 + 1] != n / 2 + 1)
            try_swap(argsort[n / 2 + 1], n / 2 + 1);

        rep(i, 1, n / 2)
            try_swap(argsort[i], n - argsort[n - i + 1] + 1);

        rep(i, 1, n / 2) {
            const int a = argsort[i], b = i;
            while (argsort[i] != i || argsort[i] + argsort[n - i + 1] != n + 1)
                try_swap(a, b);
        }

        cerr << tot << '\n';
        cout << "!" << endl;
    }

    return 0;
}