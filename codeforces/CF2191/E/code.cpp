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
    // #ifdef ONLINE_JUDGE
    //     ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    // #endif

    int T; cin >> T;
    while (T--) {
        int n;
        cin >> n;

        vector<int> r(n + 1, 0);
        rep(i, 1, n)
            r[i] = i;

        // vector<int> p(n + 1, 0);
        // rep(i, 1, n)
        //     cin >> p[i];

        vector<vector<int>> d(0);
        const bool smart = (n <= 5000);
        if (smart) {
            d.resize(n + 1, vector<int>(n + 1, 0));
            rep(i, 1, n) {
                rep(j, 1, n) {
                    d[i][j] = 0;
                }
            }
        }

        map<pair<int, int>, int> asked;

        auto connect = [&](int u, int v) {
            rep(w, 1, n)
                if (d[v][w] == -1)
                    d[u][w] = -1;
            rep(w, 1, n)
                if (d[u][w] == 1)
                    d[v][w] = 1;
        };

        auto less = [&](int a, int b) -> bool {
            if (a == b)
                return 0;
            if (smart && d[a][b] != 0)
                return d[a][b] == -1 ? 1 : 0;
            if (asked[make_pair(a, b)])
                return asked[make_pair(a, b)] - 1;

            // return p[a] < p[b];
            cout << "? " << a << ' ' << b << endl;
            int rtn;
            cin >> rtn;

            asked[make_pair(a, b)] = rtn + 1;
            asked[make_pair(b, a)] = !(rtn + 1);
            if (smart) {
                d[a][b] = (rtn ? -1 : 1);
                d[b][a] = (rtn ? 1 : -1);
                if (rtn)
                    connect(a, b);
                else
                    connect(b, a);
            }

            return rtn;
        };

        auto answer = [&]() {
            cout << "! ";
            rep(i, 1, n - 1)
                cout << r[i] << ' ';
            cout << r[n] << endl;
        };

        int f;
        vector<int> val(n + 1, 0);
        rep(i, 1, n - 1)
            val[i] = less(i, i + 1);
        for (f = n - 2; f >= 1; --f) {
            if (val[f] && !val[f + 1])
                break;
        }

        if (!(f >= 1)) {
            cout << "! -1" << endl;
            continue;
        }

        int g;
        for (g = n; g >= f + 2; --g) {
            if (less(g, f + 1)) {
                break;
            }
        }
        assert(g >= f + 2);

        vector<int> sorted;

        int lt = f + 1, rt = g - 1;
        while (lt <= rt) {
            const int mid = lt + rt >> 1;
            if (less(mid, mid + 1))
                rt = mid - 1;
            else
                lt = mid + 1;
        }
        const int fst_inc = rt + 1;

        vector<int> a, b;
        per(i, fst_inc - 1, f + 1)
            a.push_back(i);
        rep(i, fst_inc, g)
            b.push_back(i);

        for (int i = 0, j = 0; i < a.size() || j < b.size(); ) {
            if (j < b.size() && (i == a.size() || less(b[j], a[i])))
                sorted.push_back(b[j++]);
            else if (i < a.size() && (j == b.size() || less(a[i], b[j])))
                sorted.push_back(a[i++]);
        }

        rep(i, f + 1, g)
            r[i] = sorted[i - f - 1];

        lt = f + 1, rt = g - 1;
        while (lt <= rt) {
            const int mid = lt + rt >> 1;
            if (less(f, r[mid]))
                rt = mid - 1;
            else
                lt = mid + 1;
        }
        const int fst_greater = rt + 1;

        swap(r[f], r[fst_greater]);

        answer();
    }

    return 0;
}



