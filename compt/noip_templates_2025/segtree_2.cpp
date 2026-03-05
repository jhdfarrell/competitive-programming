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

int n, q, m;
int a[maxn];

#define tx nodes[x]
#define lc nodes[x << 1]
#define rc nodes[x << 1 | 1]
struct SegTree {
    struct Node {
        int l, r, sz;
        int sum, add, prod;
        inline Node() {}
        inline Node(int l, int r, int val) : l(l), r(r), sz(r - l + 1), sum(val), add(0), prod(1) {}
    } nodes[maxn * 4];

    inline void pushup(int x) {
        tx.sum = (lc.sum + rc.sum) % m;
    }

    inline void pushdown(int x) {
        const int add = tx.add, prod = tx.prod;
        if (add == 0 && prod == 1)
            return;
        lc.sum = ((ll)lc.sum * prod + (ll)add * lc.sz) % m, lc.prod = (ll)lc.prod * prod % m, lc.add = ((ll)lc.add * prod + add) % m;
        rc.sum = ((ll)rc.sum * prod + (ll)add * rc.sz) % m, rc.prod = (ll)rc.prod * prod % m, rc.add = ((ll)rc.add * prod + add) % m;
        tx.prod = 1, tx.add = 0;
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

    int ql, qr, qdelt;

    void _mult(int x) {
        if (tx.l >= ql && tx.r <= qr) {
            tx.sum = (ll)tx.sum * qdelt % m;
            tx.prod = (ll)tx.prod * qdelt % m;
            tx.add = (ll)tx.add * qdelt % m;
        } else {
            pushdown(x);
            if (lc.r >= ql)
                _mult(x << 1);
            if (rc.l <= qr)
                _mult(x << 1 | 1);
            pushup(x);
        }
    }

    void mult(int l, int r, ll delt) {
        ql = l, qr = r, qdelt = delt;
        _mult(1);
    }

    void _add(int x) {
        if (tx.l >= ql && tx.r <= qr) {
            tx.sum = (tx.sum + (ll)qdelt * tx.sz) % m;
            tx.add = (tx.add + qdelt) % m;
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

    int _ask(int x) {
        if (tx.l >= ql && tx.r <= qr) {
            return tx.sum;
        } else {
            pushdown(x);
            int rtn = 0;
            if (lc.r >= ql)
                rtn = (rtn + _ask(x << 1)) % m;
            if (rc.l <= qr)
                rtn = (rtn + _ask(x << 1 | 1)) % m;
            return rtn;
        }
    }

    int ask(int l, int r) {
        ql = l, qr = r;
        return _ask(1);
    }
} segtree;

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    cin >> n >> q >> m;
    rep(i, 1, n)
        cin >> a[i];
    segtree.construct();
    rep(idq, 1, q) {
        int opt;
        cin >> opt;
        if (opt == 1) {
            int l, r, delt;
            cin >> l >> r >> delt;
            segtree.mult(l, r, delt);
        } else if (opt == 2) {
            int l, r, delt;
            cin >> l >> r >> delt;
            segtree.add(l, r, delt);
        } else {
            int l, r;
            cin >> l >> r;
            const int ans = segtree.ask(l, r);
            cout << (ans % m + m) % m << '\n';
        }
    }

    return 0;
}