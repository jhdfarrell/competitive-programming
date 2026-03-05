#include <iostream>
#include <algorithm>
#include <cstring>
#include <string>
#include <cstdio>
#include <cstdlib>
#include <cassert>
#include <map>
#include <set>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <stack>
#include <functional>
#include <queue>
using namespace std;

// #define ONLINE_JUDGE

#define fi first
#define se second
typedef long long ll;
typedef unsigned long long ull;
// #define int ll

constexpr int maxn = 4010;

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

int rev(int x) {
    return fstpow(x, mod - 2);
}

int prod[maxn];
int rev_prod[maxn];

int n, m;
struct Edge {
    int u, v, nxt;
} edges[maxn * 2];
int cnt_edge = 1, head[maxn];
void add(int u, int v) {
    edges[++cnt_edge] = { u, v, head[u] };
    head[u] = cnt_edge;
}

int s[maxn];
int cnt[maxn];
int count(int u, int fa = 0) {
    s[u] = 1;
    for (int vw = head[u]; vw; vw = edges[vw].nxt) {
        const int v = edges[vw].v;
        if (v == fa)
            continue;
        count(v, u);
        s[u] += s[v];
    }

    cnt[u] = prod[s[u] - 1];
    for (int vw = head[u]; vw; vw = edges[vw].nxt) {
        const int v = edges[vw].v;
        if (v == fa)
            continue;
        cnt[u] = (ll)cnt[u] * rev_prod[s[v]] % mod * cnt[v] % mod;
    }

    return cnt[u];
}

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    prod[0] = 1;
    for (int i = 1; i < maxn; ++i)
        prod[i] = prod[i - 1] * (ll)i % mod;
    for (int i = 0; i < maxn; ++i) {
        rev_prod[i] = rev(prod[i]);
    }

    int T;
    cin >> T;
    while (T--) {
        cin >> n;

        cnt_edge = 1;
        for (int i = 1; i <= n; ++i)
            head[i] = 0;

        for (int i = 1, u, v; i < n; ++i) {
            cin >> u >> v;
            add(u, v);
            add(v, u);
        }

        int ans_1 = 0LL;
        for (int r = 1; r <= n; ++r) {
            const int cont = count(r);
            ans_1 += cont;
            ans_1 %= mod;
        }

        int ans = ans_1 * (ll)rev(prod[n - 1]) % mod * (ll)rev(prod[n]) % mod;
        ans = ((ans % mod) + mod) % mod;
        cout << ans << '\n';
    }

    return 0;
}
