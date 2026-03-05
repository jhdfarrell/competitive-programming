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
constexpr int inf = 0x3fffffff;
inline int mmod(const int x) {
    return x < mod ? x >= 0 ? x : x + mod >= 0 ? x + mod : (x % mod + mod) % mod : x - mod < mod ? x - mod : x % mod;
}

#define tx nodes[x]
#define lc nodes[x<<1]
#define rc nodes[x<<1|1]
struct SegTree {
    struct Node {
        int l, r, val;
    };
    vector<Node> nodes;

    inline void pushup(int x) {
        tx.val = min(lc.val, rc.val);
    }

    SegTree(int n, int val) {
        nodes.resize(n * 4 + 1);
        construct(1, 1, n, val);
    }

    void construct(int x, int l, int r, int val) {
        tx.l = l, tx.r = r, tx.val = val;
        if (l < r) {
            const int mid = l + r >> 1;
            construct(x << 1, l, mid, val);
            construct(x << 1 | 1, mid + 1, r, val);
        }
    }

    void update_min(int x, int ind, int val) {
        if (tx.l == tx.r && tx.l == ind) {
            tx.val = min(tx.val, val);
            return;
        }
        if (lc.r >= ind)
            update_min(x << 1, ind, val);
        else
            update_min(x << 1 | 1, ind, val);
        pushup(x);
    }

    int query_min(int x, int l, int r) {
        if (tx.l >= l && tx.r <= r) {
            return tx.val;
        }
        int rtn = inf;
        if (lc.r >= l)
            rtn = min(rtn, query_min(x << 1, l, r));
        if (rc.l <= r)
            rtn = min(rtn, query_min(x << 1 | 1, l, r));
        return rtn;
    }
};

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int T; cin >> T;
    while (T--) {
        int n, q;
        cin >> n >> q;
        vector<int> a(n + 1, 0);
        for (int i = 1; i <= n; ++i)
            cin >> a[i];
        vector<pair<int, int>> queries(q + 1);
        for (int i = 1; i <= q; ++i) {
            int l, r;
            cin >> l >> r;
            queries[i] = make_pair(l, r);
        }

        vector<int> fst_low(n + 2, n + 1);
        stack<int> stk;
        for (int i = 1; i <= n; ++i) {
            while (!stk.empty() && a[stk.top()] > a[i]) {
                fst_low[stk.top()] = i;
                stk.pop();
            }
            stk.push(i);
        }

        vector<int> fst_hig(n + 2, 0);
        while (!stk.empty())
            stk.pop();
        for (int i = n; i >= 1; --i) {
            while (!stk.empty() && a[stk.top()] < a[i]) {
                fst_hig[stk.top()] = i;
                stk.pop();
            }
            stk.push(i);
        }

        SegTree tree(n, n + 1);
        for (int i = 1; i <= n; ++i) {
            if (fst_low[i] == n + 1 || fst_hig[i] == 0)
                continue;
            tree.update_min(1, fst_hig[i], fst_low[i]);
        }

        for (int i = 1; i <= q; ++i) {
            const int l = queries[i].first, r = queries[i].second;
            const bool ans = (tree.query_min(1, l, r) > r);
            cout << (ans ? "yes" : "no") << '\n';
        }
    }

    return 0;
}