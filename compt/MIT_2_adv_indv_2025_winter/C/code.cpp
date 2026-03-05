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

constexpr int maxn = 200010, maxq = 200010, mlg = 61;
constexpr int max_nodes = maxq * mlg;

inline void madd(ll& rtn, ll add) {
    rtn += add;
    rtn %= mod;
}

int n, k, q;
struct Query {
    ll day;
    int color;
    inline Query(ll day, int color) : day(day), color(color) {}
};
vector<Query> pushes[maxn], poppes[maxn];

struct Trie {
    struct Node {
        int cnt, nxt[2];
        ll val;
        inline void clear() {
            nxt[0] = nxt[1] = 0;
            val = 0LL;
            cnt = 0;
        }
    } nodes[max_nodes];
    int cnt_nodes = 0;

    ll cont = 0LL;

    void clear() {
        cnt_nodes = 0;
        nodes[++cnt_nodes].clear();
        cont = 0LL;
    }

    void add(ll day, int color) {
        const ll orig_day = day;

        int x = 1;
        stack<int> ord;

        nodes[1].cnt += 1;
        for (int b = k - 1; b >= 0; --b) {
            const bool bit = day & 1;
            ord.push(x);

            if (!nodes[x].nxt[bit]) {
                nodes[x].nxt[bit] = ++cnt_nodes;
                nodes[cnt_nodes].clear();
            }
            x = nodes[x].nxt[bit];
            day >>= 1;

            nodes[x].cnt += 1;
        }

        assert(x);
        madd(nodes[x].val, color);
        assert(nodes[x].cnt == 1);
        while (!ord.empty()) {
            const int y = ord.top();
            ord.pop();
            if (nodes[nodes[y].nxt[0]].cnt && nodes[nodes[y].nxt[1]].cnt)
                nodes[y].val = (nodes[nodes[y].nxt[0]].val + nodes[nodes[y].nxt[1]].val) % mod;
            else if (nodes[nodes[y].nxt[0]].cnt)
                nodes[y].val = nodes[nodes[y].nxt[0]].val * 2LL % mod;
            else if (nodes[nodes[y].nxt[1]].cnt)
                nodes[y].val = nodes[nodes[y].nxt[1]].val * 2LL % mod;
            else
                assert(false);
            // cerr << nodes[y].val << '\n';
        }

        cont = nodes[1].val;
    }

    void rem(ll day, int color) {
        const ll orig_day = day;

        int x = 1;
        stack<int> ord;

        nodes[1].cnt -= 1;
        for (int b = k - 1; b >= 0; --b) {
            const bool bit = day & 1;
            ord.push(x);

            x = nodes[x].nxt[bit];
            day >>= 1;

            nodes[x].cnt -= 1;
        }

        assert(x);
        madd(nodes[x].val, -color);
        while (!ord.empty()) {
            const int y = ord.top();
            ord.pop();
            if (nodes[nodes[y].nxt[0]].cnt && nodes[nodes[y].nxt[1]].cnt)
                nodes[y].val = (nodes[nodes[y].nxt[0]].val + nodes[nodes[y].nxt[1]].val) % mod;
            else if (nodes[nodes[y].nxt[0]].cnt)
                nodes[y].val = nodes[nodes[y].nxt[0]].val * 2LL % mod;
            else if (nodes[nodes[y].nxt[1]].cnt)
                nodes[y].val = nodes[nodes[y].nxt[1]].val * 2LL % mod;
            else {
                assert(nodes[y].cnt == 0);
                nodes[y].val = 0;
            }
        }

        cont = nodes[1].val;
    }
} trie;

struct Query_Orig {
    ll d;
    int x, y, c;
} ques[maxq];

ll flip(ll x) {
    ll rtn = 0LL;
    rep(i, 1, k)
        rtn = (rtn << 1LL) | (x & 1LL),
        x >>= 1LL;
    return rtn;
}

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int T; cin >> T;
    while (T--) {
        cin >> n >> k >> q;
        rep(i, 1, n) pushes[i].clear(), poppes[i].clear();
        rep(idq, 1, q) {
            ll d;
            int x, y, c;
            cin >> d >> x >> y >> c;
            d = flip(d);
            ques[idq] = Query_Orig({ d, x, y, c });
            pushes[x].emplace_back(d, c);
            poppes[y].emplace_back(d, c);
        }

        ll ans = 0LL;

        trie.clear();
        rep(i, 1, n) {
            for (Query& Q : pushes[i]) {
                trie.add(Q.day, Q.color);
            }

            madd(ans, trie.cont);

            // ll cont_b = 0LL;
            // rep(st, 0, (1LL << k) - 1) {
            //     int mx_day = -1, mx_col;
            //     rep(idq, 1, q) {
            //         const ll d = ques[idq].d;
            //         const int x = ques[idq].x, y = ques[idq].y, c = ques[idq].c;
            //         if (x <= i && y >= i) {
            //             if ((d ^ st) > mx_day) {
            //                 mx_day = (d ^ st);
            //                 mx_col = c;
            //             }
            //         }
            //     }
            //     if (mx_day >= 0) {
            //         madd(cont_b, mx_col);
            //     }
            // }
            // assert(trie.cont == cont_b);

            for (Query& Q : poppes[i]) {
                trie.rem(Q.day, Q.color);
            }
        }

        cout << (ans % mod + mod) % mod << '\n';
    }

    return 0;
}