#include <iostream>
#include <cstdio>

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

constexpr int maxn = 10010, maxm = 50010;

struct Map {
    struct Edge {
        int v, nxt;
    } edges[maxm << 1];
    int cnt_edge = 1, head[maxn];
    void add(int u, int v) {
        edges[++cnt_edge] = { v, head[u] };
        head[u] = cnt_edge;
    }
} mp;

int top, stk[maxm << 1];
void dfs(int u) {
    for (int vw = mp.head[u]; vw; vw = mp.head[u]) {
        const int v = mp.edges[vw].v;
        mp.head[u] = mp.edges[vw].nxt;
        dfs(v);
        stk[++top] = v;
    }
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    int n, m; cin >> n >> m;
    for (int i = 1, u, v; i <= m; ++i) {
        cin >> u >> v;
        mp.add(u, v), mp.add(v, u);
    }
    dfs(1);
    cout << "1\n";
    while (top)
        cout << stk[top--] << '\n';

    #ifndef TEST
    while (true);
    #endif

    return 0;
}