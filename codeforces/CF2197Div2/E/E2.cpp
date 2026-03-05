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

constexpr int k_max = 1 << 30;

signed main() {
    // #ifdef ONLINE_JUDGE
    //     ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    // #endif

    int T; cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<pair<int, int>> edges;
        vector<int> res;
        map<pair<int, int>, bool> in_edges;
        int cnt_ask = 0;
        auto ask = [&](int k) -> void {
            if (k == 1) {
                res.clear();
                res.push_back(1);
                return;
            }

            assert(k <= k_max);
            cout << "? " << k << endl;

            ++cnt_ask;

#ifndef ONLINE_JUDGE
            if (n == 5) {
                res.clear();
                if (k <= 7) {
                    res.push_back(1);
                    if (2 <= k && k <= 4)
                        res.push_back(2);
                    if (5 <= k && k <= 7)
                        res.push_back(3);
                    if (k == 3)
                        res.push_back(4);
                    if (k == 4)
                        res.push_back(5);
                    if (k == 6)
                        res.push_back(4);
                    if (k == 7)
                        res.push_back(5);
                } else if (k <= 10) {
                    res.push_back(2);
                    if (k == 9)
                        res.push_back(4);
                    if (k == 10)
                        res.push_back(5);
                } else if (k <= 13) {
                    res.push_back(3);
                    if (k == 12)
                        res.push_back(4);
                    if (k == 13)
                        res.push_back(5);
                } else if (k <= 15) {
                    if (k == 14)
                        res.push_back(4);
                    if (k == 15)
                        res.push_back(5);
                } else {
                    // 0
                }
                cerr << res.size() << '\n';
                for (int x : res)
                    cerr << x << ' ';
                cerr << '\n';

                for (int i = 1; i < res.size(); ++i) {
                    const auto p = make_pair(res[i - 1], res[i]);
                    if (!in_edges[p]) {
                        in_edges[p] = true;
                        edges.push_back(p);
                    }
                }

                return;
            }
#endif

            int q;
            cin >> q;
            res.clear();
            rep(i, 1, q) {
                int a;
                cin >> a;
                res.push_back(a);
            }

            for (int i = 1; i < res.size(); ++i) {
                const auto p = make_pair(res[i - 1], res[i]);
                if (!in_edges[p]) {
                    in_edges[p] = true;
                    edges.push_back(p);
                }
            }
        };

        // rep(i, 1, 16)
        //     ask(i);

        vector<int> weight(n + 1, 0), rec(n + 1, 0);

        vector<int> lst;
        int cur = 1;
        while (true) {
            ask(cur);
            if (res.empty()) {
                break;
            }

            int u_id = lst.size();
            for (int i = 0; i < min(lst.size(), res.size()); ++i) {
                if (lst[i] != res[i]) {
                    u_id = i;
                    break;
                }
            }
            assert(u_id < res.size());
            const int u = res[u_id];

            for (int i = u_id; i < lst.size(); ++i) {
                const int pt = lst[i];
                if (!weight[pt])
                    weight[pt] = cur - rec[pt];
            }

            for (int i = u_id; i < res.size(); ++i) {
                const int pt = res[i];
                if (!rec[pt])
                    rec[pt] = cur;
            }

            lst = res;

            int mv = 1;
            for (int i = u_id; i < res.size(); ++i) {
                const int pt = res[i];
                if (weight[pt]) {
                    mv = weight[pt];
                    break;
                }
            }
            cur += mv;

            if (res[0] == n && weight[n]) {
                break;
            }
        }

        const int m = edges.size();
        cout << "! " << m << endl;
        assert(cnt_ask <= n + m);
        for (auto p : edges) {
            cout << p.first << ' ' << p.second << endl;
        }
    }

    return 0;
}


