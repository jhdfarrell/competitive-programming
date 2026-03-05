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

inline void massert(const bool exp) {
    if (!exp) {
#ifndef ONLINE_JUDGE
        while (1);
#endif
        return;
    }
}

constexpr int mod = 1000000007;
inline int mmod(const int x) {
    return x < mod ? x >= 0 ? x : x + mod >= 0 ? x + mod : (x % mod + mod) % mod : x - mod < mod ? x - mod : x % mod;
}

constexpr int maxn = 300010;

#define tx nodes[x]
#define lc nodes[x << 1]
#define rc nodes[x << 1 | 1]
struct BinaryTree {
    struct Node {
        int l, r, mx, lazy_delta;
    };
    vector<Node> nodes;

    inline void pushup(int x) {
        tx.mx = max(lc.mx, rc.mx);
    }

    inline void pushdown(int x) {
        if (tx.lazy_delta) {
            lc.mx += tx.lazy_delta;
            rc.mx += tx.lazy_delta;

            lc.lazy_delta += tx.lazy_delta;
            rc.lazy_delta += tx.lazy_delta;

            tx.lazy_delta = 0;
        }
    }

    BinaryTree(const int n) {
        nodes.reserve(n * 4 + 10);
        construct(1, 0, n);
    }

    void construct(int x, int l, int r) {
        tx = Node({ l, r, 0, 0 });
        if (l == r)
            return;
        const int mid = l + r >> 1;
        construct(x << 1, l, mid);
        construct(x << 1 | 1, mid + 1, r);
        pushup(x);
    }

    void add(int x, int l, int r, int delta) {
        if (tx.l >= l && tx.r <= r) {
            tx.mx += delta;
            tx.lazy_delta += delta;
            return;
        }

        pushdown(x);
        if (lc.r >= l)
            add(x << 1, l, r, delta);
        if (rc.l <= r)
            add(x << 1 | 1, l, r, delta);
        pushup(x);
    }

    void set_zero(int x, int pos) {
        if (tx.l == tx.r) {
            tx.mx = 0;
            return;
        }

        pushdown(x);
        if (lc.r >= pos)
            set_zero(x << 1, pos);
        if (rc.l <= pos)
            set_zero(x << 1 | 1, pos);
        pushup(x);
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
        vector<int> a(n + 1, 0);
        for (int i = 1; i <= n; ++i)
            cin >> a[i];

        // vector<int> b(n + 1, 0);
        BinaryTree tree(n);
        for (int i = 1; i <= n; ++i) {
            // for (int j = 0; j < a[i]; ++j)
            //     ++b[j];
            // b[a[i]] = 0;

            // int mx = 0;
            // for (int j = 0; j <= n; ++j)
            //     mx = max(mx, b[j]);
            // cout << mx << ' ';

            if (a[i] > 0)
                tree.add(1, 0, a[i] - 1, 1);
            tree.set_zero(1, a[i]);
            const int ans = tree.nodes[1].mx;
            cout << ans << ' ';
        }
        cout << '\n';
    }

    return 0;
}