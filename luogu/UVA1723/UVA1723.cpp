#include <iostream>
#include <cstdio>
#include <queue>
#include <cstring>
#include <algorithm>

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

constexpr int maxn = 50001, maxm = 150000, ext = 10;

struct Line {
    static Line lines[maxm + ext];
    static int cnt, head[maxn + ext];
    int v, w, nxt;
    static void clear() {
        Line::cnt = 0;
        memset(head, 0, sizeof(head));
    }
    static void add(int u, int v, int w) {
        lines[++cnt] = { v, w, head[u] };
        head[u] = cnt;
    }
} Line::lines[maxm + ext];
int Line::cnt = 0, Line::head[maxn + ext];

bool vis[maxn + ext];
int dis[maxn + ext];
void spfa(const int beg) {
    memset(dis, -1, sizeof(dis));
    queue<int> que;
    que.push(beg), dis[beg] = 0, vis[beg] = true;
    while (!que.empty()) {
        const int u = que.front(); que.pop();
        vis[u] = false;
        for (int vw = Line::head[u]; vw; vw = Line::lines[vw].nxt) {
            const int v = Line::lines[vw].v, w = Line::lines[vw].w;
            if (dis[u] + w > dis[v]) {
                dis[v] = dis[u] + w;
                if (!vis[v])
                    que.push(v), vis[v] = true;
            }
        }
    }
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    int T; cin >> T;
    while (T--) {
        Line::clear();
        int n;
        cin >> n;
        int mx = 0;
        for (int i = 1, a, b, c; i <= n; ++i) {
            cin >> a >> b >> c;
            ++a, ++b;
            mx = max(mx, b);
            Line::add(a - 1, b, c);
        }
        for (int i = 0; i < mx; ++i)
            Line::add(i, i + 1, 0), Line::add(i + 1, i, -1);
        spfa(0);
        cout << dis[mx] << '\n';
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}