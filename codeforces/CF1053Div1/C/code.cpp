// #include <bits/stdc++.h>
#include <algorithm>
#include <iostream>
#include <iomanip>
#include <set>
#include <map>
#include <unordered_map>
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
#define pii pair<int, int>
#define fi first
#define se second
#define veci vector<int>
#define rep(i, l, r) for (int (i) = (l); (i) <= (r); ++(i))
#define per(i, r, l) for (int (i) = (r); (i) >= (l); --(i))

constexpr int mod = 1000000007;
inline int mmod(const int x) { return x < mod ? x >= 0 ? x : x + mod >= 0 ? x + mod : (x % mod + mod) % mod : x - mod < mod ? x - mod : x % mod; }
inline ll mmod(const ll x) { return x < mod ? x >= 0 ? x : x + mod >= 0 ? x + mod : (x % mod + mod) % mod : x - mod < mod ? x - mod : x % mod; }

constexpr ll inf_ll = 0x7fffffffffffffffLL;

#define tx nodes[x]
#define lc nodes[x<<1]
#define rc nodes[x<<1|1]
struct SegTree {
    struct Node {
        int l, r;
        ll mx;
        ll lazy;
    };
    vector<Node> nodes;
    inline void pushdown(int x) {
        if (tx.lazy) {
            lc.mx += tx.lazy, rc.mx += tx.lazy;
            lc.lazy += tx.lazy, rc.lazy += tx.lazy;
            tx.lazy = 0LL;
        }
    }
    inline void pushup(int x) {
        tx.mx = max(lc.mx, rc.mx);
    }
    void construct(int x, int l, int r) {
        tx.l = l, tx.r = r;
        if (l == r) {
            tx.mx = 0LL;
        } else {
            const int mid = l + r >> 1;
            construct(x << 1, l, mid);
            construct(x << 1 | 1, mid + 1, r);
            pushup(x);
        }
    }
    SegTree(int n) {
        nodes.resize((n + 1) * 4 + 10);
        construct(1, 1, n + 1);
    }
    void add(int x, int l, int r, ll d) {
        if (tx.l >= l && tx.r <= r) {
            tx.mx += d, tx.lazy += d;
        } else {
            pushdown(x);
            if (lc.r >= l)
                add(x << 1, l, r, d);
            if (rc.l <= r)
                add(x << 1 | 1, l, r, d);
            pushup(x);
        }
    }
    ll get_max(int x, int l, int r) {
        if (tx.l >= l && tx.r <= r) {
            return tx.mx;
        } else {
            pushdown(x);
            ll rtn = -inf_ll;
            if (lc.r >= l)
                rtn = max(rtn, get_max(x << 1, l, r));
            if (rc.l <= r)
                rtn = max(rtn, get_max(x << 1 | 1, l, r));
            return rtn;
        }
    }
};

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int T; cin >> T;
    while (T--) {
        int n;
        cin >> n;
        veci v(n + 1, 0), a(n + 1, 0), b(n + 1, 0), posb(n + 1, 0);
        rep(i, 1, n) cin >> v[i];
        rep(i, 1, n) cin >> a[i];
        rep(i, 1, n) { cin >> b[i]; posb[b[i]] = i; }

        // vector<ll> dp(n + 1, 0LL);
        // rep(i, 1, n) {
        //     ll mx = -inf_ll;
        //     rep(j, 0, posb[a[i]] - 1)
        //         mx = max(mx, dp[j]),
        //         dp[j] += v[a[i]];
        //     dp[posb[a[i]]] = mx;
        // }

        SegTree dp(n + 1);
        rep(i, 1, n) {
            const ll mx = dp.get_max(1, 1, posb[a[i]]);
            dp.add(1, 1, posb[a[i]], v[a[i]]);
            dp.add(1, posb[a[i]] + 1, posb[a[i]] + 1, -dp.get_max(1, posb[a[i]] + 1, posb[a[i]] + 1));
            dp.add(1, posb[a[i]] + 1, posb[a[i]] + 1, mx);
        }

        // ll mx = -inf_ll;
        // rep(i, 0, n)
        //     mx = max(mx, dp[i]);
        const ll mx = dp.get_max(1, 1, n + 1);
        cout << mx << '\n';
    }

    return 0;
}