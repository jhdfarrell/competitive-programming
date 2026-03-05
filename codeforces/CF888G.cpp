#pragma GCC optimize("O2")
#include <iostream>
#include <cstdio>
#include <set>
#include <vector>
#include <algorithm>
#include <unordered_set>
#include <cstdlib>

// #ifndef ONLINE_JUDGE
// #define ONLINE_JUDGE
// #endif

#ifdef ONLINE_JUDGE
#define TEST
#endif
#ifndef TEST
#define DEBUG
#endif

typedef long long ll;

using namespace std;

#ifdef DEBUG
constexpr bool debug = true;
#else
constexpr bool debug = false;
#endif

constexpr int maxn = 200010, mlg = 30, maxtrienode = maxn * (mlg + 2);

inline void read(int &rtn) {
    char c = getchar();
    rtn = 0;
    while (c < '0' || c > '9')
        c = getchar();
    while (c >= '0' && c <= '9')
        rtn = (rtn << 3) + (rtn << 1) + c - 48, c = getchar();
}

inline void myAssert(const bool exp, const char *str) {
    if (!exp) {
        cout << str;
        exit(1);
    }
}

int cnt_trie = 1, cnt_hash = 0, lc[maxtrienode], rc[maxtrienode], trieCnt[maxtrienode], corr[maxtrienode];
unordered_set<int> trieSet[maxn];
inline void trieAdd(int num, int ind) {
    int x = 1;
    for (int k = mlg - 1; ~k; --k) {
        ++trieCnt[x];
        if (num & 1 << k) x = (rc[x] ? rc[x] : rc[x] = ++cnt_trie);
        else x = (lc[x] ? lc[x] : lc[x] = ++cnt_trie);
    }
    ++trieCnt[x];
    if (!corr[x]) corr[x] = ++cnt_hash;
    trieSet[corr[x]].insert(ind);
}
inline void trieDel(int num, int ind) {
    int x = 1;
    for (int k = mlg - 1; ~k; --k) {
        --trieCnt[x];
        if (num & 1 << k) x = (rc[x] ? rc[x] : rc[x] = ++cnt_trie);
        else x = (lc[x] ? lc[x] : lc[x] = ++cnt_trie);
    }
    --trieCnt[x];
    if (!corr[x]) corr[x] = ++cnt_hash;
    trieSet[corr[x]].erase(ind);
}
inline pair<int, int> trieMin(int num) {
    int x = 1, cur = 0;
    for (int k = mlg - 1; ~k; --k) {
        // myAssert(lc[x] || rc[x], "trieMax: lc,rc empty\n");
        const int tk = 1 << k;
        if (num & tk)
            if (trieCnt[rc[x]])
                x = rc[x], cur |= tk;
            else x = lc[x];
        else
            if (trieCnt[lc[x]])
                x = lc[x];
            else x = rc[x], cur |= tk;
    }
    // myAssert(trieCnt[x] > 0 && trieSet[corr[x]].size(), "trieMax: node not found\n");
    return make_pair(cur, *trieSet[corr[x]].begin());
}

int fa[maxn];
vector<int> bel[maxn];
int find(int x) {
    return fa[x] == x ? x : fa[x] = find(fa[x]);
}
inline void merge(int x, int y) {
    if (find(x) == find(y)) return;
    if (fa[x] < fa[y]) swap(x, y);
    fa[fa[x]] = fa[y];
}

int n, a[maxn];
// struct { int u, v, w; } mn_edges[maxn];

int main() {
    // type in your program here
    read(n);
    for (int i = 1; i <= n; ++i)
        read(a[i]);
    // n = 200000;
    // for (int i = 1; i <= n; ++i)a[i] = rand(), fa[i] = i, trieAdd(a[i], i, 1);
    sort(a + 1, a + n + 1);
    n = unique(a + 1, a + n + 1) - a - 1;
    for (int i = 1; i <= n; ++i)
        fa[i] = i, trieAdd(a[i], i);
    
    int n_comp = n;
    ll ans = 0LL;
    while (n_comp > 1) {
        for (int i = 1; i <= n; ++i)
            if (fa[i] == i)
                bel[i].clear();
        for (int i = 1; i <= n; ++i)
            bel[find(i)].push_back(i);
        for (int i = 1; i <= n; ++i) {
            if (fa[i] != i) continue;
            for (int x : bel[i])
                trieDel(a[x], x);
            int mn_u = 0, mn_v = 0, mn_w = 0x3f3f3f3f;
            for (int x : bel[i]) {
                const auto mn = trieMin(a[x]);
                if ((a[x] ^ mn.first) < mn_w)
                    mn_w = (a[x] ^ mn.first), mn_u = x, mn_v = mn.second;
            }
            for (int x : bel[i])
                trieAdd(a[x], x);
            // if (find(mn_u) == find(mn_v))
            //     continue;
            --n_comp;
            merge(mn_u, mn_v);
            ans += mn_w;
        }
    }
    printf("%lld", ans);

    #ifndef TEST
    while (true);
    #endif

    return 0;
}