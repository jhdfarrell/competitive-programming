#include <iostream>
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

constexpr int maxn = 100010, inf = 1000000000;

constexpr int max(const int a, const int b, const int c) {
    return max(max(a, b), c);
}

struct Camera {
    int x, t, ind;
    constexpr bool operator<(const Camera &oth) const {
        return t < oth.t;
    }
}cameras[maxn];

int n, q, pre[maxn], suf[maxn], proj[maxn];

void input() {
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> cameras[i].x >> cameras[i].t, cameras[i].ind = i;
    sort(cameras + 1, cameras + n + 1);
    for (int i = 1; i <= n; ++i)
        proj[cameras[i].ind] = i;
}

int velocity(const Camera &a, const Camera &b, const int debug = 0) {
    if (debug && b.t <= a.t) while (true);
    return abs(b.x - a.x) / (b.t - a.t);
}

void preprocess() {
    pre[0] = pre[1] = suf[n] = suf[n + 1] = 0;
    for (int i = 2; i <= n; ++i)
        pre[i] = max(velocity(cameras[i - 1], cameras[i]), pre[i - 1]);
    for (int i = n - 1; i; --i)
        suf[i] = max(velocity(cameras[i], cameras[i + 1]), suf[i + 1]);
}

void queries() {
    int u, v;
    cameras[0].t = -1, cameras[n + 1].t = inf + 1;
    while (q--) {
        cin >> u >> v;
        const Camera nw = { cameras[proj[u]].x, v, 0 };
        const int poslst = lower_bound(cameras + 1, cameras + n + 1, nw) - cameras - 1;
        const int posnxt = upper_bound(cameras + 1, cameras + n + 1, nw) - cameras;
        cameras[0].x = cameras[n + 1].x = nw.x;
        const int ans = max(
            max(pre[proj[u] - 1], suf[proj[u] + 1]),
            velocity(cameras[poslst], nw, 0),
            velocity(nw, cameras[posnxt], 0)
        );
        cout << ans << '\n';
    }
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    input(); preprocess(); queries();

    #ifndef TEST
    while (true);
    #endif

    return 0;
}