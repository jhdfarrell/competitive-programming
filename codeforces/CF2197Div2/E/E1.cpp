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
        auto ask = [&](ll k) -> void {
            assert(k <= k_max);
            cout << "? " << k << endl;
            int q;
            cin >> q;
            res.clear();
            rep(i, 1, q) {
                int a;
                cin >> a;
                res.push_back(a);
            }
        };

        ll cur = 0LL;
        for (int u = 1; u <= n; ++u) {
            cur += 1LL;
            ask(cur);
            assert(res.size() == 1);

            while (true) {
                cur += 1LL;
                ask(cur);
                assert(res.size() != 1 || res[0] != u);
                int v;
                if (res.empty() || res[0] != u) {
                    --cur;
                    break;
                } else
                    v = res[1];
                edges.emplace_back(u, v);

                ll lt = cur + 1LL, rt = k_max;
                // ll lt = cur + 1LL, rt = 16LL;
                while (lt <= rt) {
                    const ll mid = lt + rt >> 1LL;
                    ask(mid);
                    assert(res.empty() || res[0] != u || res.size() >= 2);
                    if (res.empty() || res[0] != u || res[1] != v)
                        rt = mid - 1LL;
                    else
                        lt = mid + 1LL;
                }
                const ll rlim = lt - 1LL;

                cur = rlim;
            }
        }

        const int m = edges.size();
        cout << "! " << m << endl;
        for (auto p : edges) {
            cout << p.first << ' ' << p.second << endl;
        }
    }

    return 0;
}