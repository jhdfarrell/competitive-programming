#include <iostream>
#include <cstdio>
#include <cmath>
#include <iomanip>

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

constexpr int maxn = 510, inf = 0x3f3f3f3f;

int n, s, x[maxn], y[maxn], dis[maxn][maxn];

int fa[maxn];
void stclear() {
    for (int i = 1; i <= n; ++i)
        fa[i] = i;
}
bool vis[maxn];
int stk[maxn];
int stfind(const int x) {
    // return fa[x] == x ? x : stfind(fa[x]);
    int top = 0;
    stk[++top] = x, vis[top] = false;
    while (top) {
        if (!vis[top]) {
            if (fa[stk[top]] == stk[top])
                --top;
            else vis[top] = true, stk[++top] = fa[stk[top]];
        } else {
            fa[stk[top]] = fa[fa[stk[top]]];
            --top;
        }
    }
    return fa[x];
}
void stmerge(int x, int y) {
    fa[stfind(x)] = stfind(y);
}

constexpr int dist(pair<int, int> p1, pair<int, int> p2) {
    return (p1.first - p2.first) * (p1.first - p2.first) + (p1.second - p2.second) * (p1.second - p2.second);
}

bool check(int d) {
    stclear();
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            if (dis[i][j] <= d)
                stmerge(i, j);
    for (int i = 1, cnt = 0; i <= n; ++i)
        if (stfind(i) == i && ++cnt > s)
            return false;
    return true;
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    int T; cin >> T;
    // int T = 1;
    while (T--) {
        cin >> s >> n;
        for (int i = 1; i <= n; ++i) {
            cin >> x[i] >> y[i];
        }
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= n; ++j)
                dis[i][j] = dist({ x[i], y[i] }, { x[j], y[j] });
        int lt = 0, rt = 200000000, mid;
        while (lt <= rt) {
            mid = lt + rt >> 1;
            if (check(mid)) rt = mid - 1;
            else lt = mid + 1;
        }
        cout << fixed << setprecision(2) << sqrt(rt + 1) << '\n';
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}