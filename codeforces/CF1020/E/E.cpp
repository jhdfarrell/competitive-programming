// #include <bits/stdc++.h>
#include <iostream>
#include <algorithm>
#include <cstdio>
#include <functional>
#include <algorithm>
#include <iomanip>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <set>
#include <unordered_map>
#include <map>
#include <queue>
#include <cassert>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef long double ld;
#define rep(i, l, r) for (int i = (l); i <= (r); ++i)
#define per(i, r, l) for (int i = (r); i >= (l); --i)

constexpr int maxn = 1000010;

struct Edge {
    int u, v, nxt;
} edges[maxn];
int cnt_edge = 1, head[maxn], deg[maxn];
void add(int u, int v) {
    edges[++cnt_edge] = { u, v, head[u] };
    head[u] = cnt_edge;
    edges[++cnt_edge] = { v, u, head[v] };
    head[v] = cnt_edge;
    ++deg[u], ++deg[v];
}

// void dfs(int u, int fa, int &cnt) {
//     for (int vw = head[u]; vw; vw = edges[vw].nxt) {
        
//     }
// }

int is_fst[maxn];
int non_scd_leaf[maxn];

void dfs(int u, int fa) {
    if (deg[u] != 1) {
        non_scd_leaf[u] = 0;
        for (int vw = head[u]; vw; vw = edges[vw].nxt) {
            const int v = edges[vw].v;
            if (v == fa) continue;
            dfs(v);
            non_scd_leaf[u] += non_scd_leaf[v];
            if (deg[v] == 1) {
                non_scd_leaf[u] -= 1;
                break;
            }
        }
        non_scd_leaf[u] += 1;
    }
}

void dfs2(int u, int fa, ll &ans) {
    
}

int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    #endif

    int T; cin >> T;
    while (T--) {
        int n; cin >> n;
        cnt_edge = 1, memset(head, 0, sizeof(int) * (n + 5)), memset(deg, 0, sizeof(int) * (n + 5));
        for (int i = 1, u, v; i < n; ++i)
            cin >> u >> v, add(u, v);
        
        int fst_leaf = 0;
        rep(i, 1, n) if (deg[i] == 1) ++fst_leaf;
        ll ans = (ll)fst_leaf * (n - fst_leaf);

        non_scd_leaf = 0;
        vector<int> is_scd(n + 1, 0);
        rep(u, 1, n) {
            
            if (!is_scd[u]) ++non_scd_leaf;
        }
        
        memset(is_fst, 0, sizeof(int) *(n + 5));
        rep(i, 1, n) if (deg[i] == 1) is_fst[i] == 1;

        dfs(1, 0);

        cout << ans << '\n';
    }

    return 0;
}
