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

constexpr int maxn = 100010, maxm = 100010;

int n, q;
ll a[maxn];

#define tx nodes[x]
#define lc nodes[x<<1]
#define rc nodes[x << 1 | 1]
struct SegTree {
    struct Node {
        int l, r, sz;
        ll sum, lazy;
        inline Node() {}
        inline Node(int l, int r, ll val) : l(l), r(r), sz(r - l + 1), sum(val), lazy(0LL) {}
    } nodes[maxn * 4];

    inline void pushup(int x) {
        tx.sum = lc.sum + rc.sum;
    }

    inline void pushdown(int x) {
        const ll lazy = tx.lazy;
        if (!lazy) return;
        lc.lazy += lazy, lc.sum += lazy * lc.sz;
        rc.lazy += lazy, rc.sum += lazy * rc.sz;
        tx.lazy = 0LL;
    }

    void _construct(int x, int l, int r) {
        if (l == r) {
            tx = Node(l, r, a[l]);
        } else {
            tx = Node(l, r, 0);
            const int mid = l + r >> 1;
            _construct(x << 1, l, mid);
            _construct(x << 1 | 1, mid + 1, r);
            pushup(x);
        }
    }

    void construct() {
        _construct(1, 1, n);
    }

    int ql, qr;
    ll qdelt;

    void _add(int x) {
        if (tx.l >= ql && tx.r <= qr) {
            tx.sum += (ll)qdelt * tx.sz;
            tx.lazy += qdelt;
        } else {
            pushdown(x);
            if (lc.r >= ql)
                _add(x << 1);
            if (rc.l <= qr)
                _add(x << 1 | 1);
            pushup(x);
        }
    }

    void add(int l, int r, ll delt) {
        ql = l, qr = r, qdelt = delt;
        _add(1);
    }

    ll _ask(int x) {
        if (tx.l >= ql && tx.r <= qr) {
            return tx.sum;
        } else {
            pushdown(x);
            ll rtn = 0LL;
            if (lc.r >= ql)
                rtn += _ask(x << 1);
            if (rc.l <= qr)
                rtn += _ask(x << 1 | 1);
            return rtn;
        }
    }

    ll ask(int l, int r) {
        ql = l, qr = r;
        return _ask(1);
    }
} segtree;

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    cin >> n >> q;
    rep(i, 1, n)
        cin >> a[i];
    segtree.construct();
    rep(idq, 1, q) {
        int opt;
        cin >> opt;
        if (opt == 1) {
            int l, r;
            ll delt;
            cin >> l >> r >> delt;
            segtree.add(l, r, delt);
        } else {
            int l, r;
            cin >> l >> r;
            const ll ans = segtree.ask(l, r);
            cout << ans << '\n';
        }
    }

    return 0;
}