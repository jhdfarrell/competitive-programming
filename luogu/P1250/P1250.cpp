#include <iostream>
#include <cstdio>
#include <queue>
#include <cstring>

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
    static void add(int u, int v, int w) {
        lines[++cnt] = { v, w, head[u] };
        head[u] = cnt;
    }
} Line::lines[maxm + ext];
int Line::cnt = 0, Line::head[maxn + ext];

int dis[maxn + ext];
void spfa(int beg) {
    memset(dis, -1, sizeof(dis));
    queue<pair<int, int>> que;
    que.push({ 0, beg }), dis[beg] = 0;
    while (!que.empty()) {
        const int u = que.front().second, cur = que.front().first;
        que.pop();
        if (dis[u] > cur) continue;
        for (int vw = Line::head[u]; vw; vw = Line::lines[vw].nxt) {
            const int v = Line::lines[vw].v, w = Line::lines[vw].w;
            if (dis[u] + w > dis[v]) {
                dis[v] = dis[u] + w;
                que.push({ dis[v], v });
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
    int n;
    cin >> n >> n;
    for (int i = 1, a, b, c; i <= n; ++i) {
        cin >> a >> b >> c;
        ++a, ++b;
        Line::add(a - 1, b, c);
    }
    for (int i = 0; i <= maxn; ++i)
        Line::add(i, i + 1, 0), Line::add(i + 1, i, -1);
    spfa(0);
    cout << dis[maxn];

    #ifndef TEST
    while (true);
    #endif

    return 0;
}