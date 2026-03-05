#include <iostream>
#include <cstdio>
#include <algorithm>
#include <cstring>
#include <queue>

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
constexpr bool debug = false;
#else
constexpr bool debug = false;
#endif

const int maxn = 48, maxm = 2000;

struct Edge {
    int u, v, w, nxt;
} edges[maxm];
int cnt_edge = 1, head[maxn];
void add(int u, int v, int w) {
    edges[++cnt_edge] = { u, v, w, head[u] };
    head[u] = cnt_edge;
}

int R[maxn], L[maxn], S[maxn];

bool spfa() {
    memset(S, 0, sizeof(S));
    queue<pair<int, int>> que;
    for (int i = 0; i < 48; ++i)
        que.push({ i, 0 });
    while (!que.empty()) {
        const int u = que.front().first, step = que.front().second;
        que.pop();
        if (step > 48) return true;
        for (int vw = head[u]; vw; vw = edges[vw].nxt) {
            const int v = edges[vw].v, w = edges[vw].w;
            if (S[u] + w > S[v]) {
                if (debug) printf("%d updated by %d, %d + %d = %d > %d\n", v, u, S[u], w, S[u] + w, S[v]);
                S[v] = S[u] + w;
                que.push({ v, step + 1 });
            }
        }
    }
    return false;
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    int T; cin >> T;
    while (T--) {
        memset(L, 0, sizeof L);
        for (int i = 0; i < 24; ++i)
            cin >> R[i], R[i + 24] = R[i];
        int n; cin >> n;
        for (int i = 0, x; i < n; ++i)
            cin >> x, ++L[x], ++L[x + 24];
        int lt = 0, rt = n, mid;
        while (lt <= rt) {
            mid = lt + rt >> 1;
            cnt_edge = 1;
            memset(head, 0, sizeof head);
            for (int i = 8; i < 48; ++i)
                add(i - 8, i, R[i]);
            for (int i = 1; i < 48; ++i)
                add(i - 1, i, 0);
            for (int i = 1; i < 48; ++i)
                add(i, i - 1, -L[i]);
            for (int i = 0; i < 24; ++i)
                add(i, i + 24, mid), add(i + 24, i, -mid);
            if (spfa()) lt = mid + 1;
            else rt = mid - 1;
        }
        if (lt > n) cout << "No Solution\n";
        else cout << rt + 1 << '\n';
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}