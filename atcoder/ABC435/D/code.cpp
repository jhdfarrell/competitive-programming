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

constexpr int maxn = 300010 * 2, maxm = 300010 * 2;

struct Edge {
    int u, v, nxt;
} edges[maxm];
int cnt_edge = 0, head[maxn];
inline void add(int u, int v) {
    edges[++cnt_edge] = { u, v, head[u] };
    head[u] = cnt_edge;
}

int n, m, q;
bool black[maxn];

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    cin >> n >> m;
    rep(i, 1, m) {
        int u, v;
        cin >> u >> v;
        add(v, u);
    }

    cin >> q;
    rep(idq, 1, q) {
        int op, u;
        cin >> op >> u;
        if (op == 1) {
            if (black[u])
                continue;
            black[u] = true;
            queue<int> que;
            que.push(u);
            while (!que.empty()) {
                const int u = que.front();
                que.pop();
                for (int vw = head[u]; vw; vw = edges[vw].nxt) {
                    const int v = edges[vw].v;
                    if (black[v])
                        continue;
                    black[v] = true;
                    que.push(v);
                }
            }
        } else {
            cout << (black[u] ? "Yes" : "No") << '\n';
        }
    }

    return 0;
}