#include <iostream>
#include <cstdio>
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

constexpr int maxn = 13, maxs = 1 << 12, inf = 0x3f3f3f3f;
constexpr ll infll = 0x3f3f3f3f3f3f3f3f;

int N, M, S, dis[maxn][maxn];

void input() {
    int u, v, w;
    memset(dis, 0x3f, sizeof(dis));
    cin >> N >> M;
    S = 1 << N;
    for (int i = 1; i <= N; ++i)
        dis[0][i] = dis[i][0] = dis[i][i] = 0;
    while (M--) {
        cin >> u >> v >> w;
        dis[u][v] = dis[v][u] = min(w, dis[u][v]);
    }
}

int state_dis[maxn], n_next[maxs];
pair<int, int> nxt[maxs][maxs];

void dfs(const int state, const int cur, const int cost, const int ind) {
    if (ind == N + 1) {
        nxt[state][++n_next[state]] = { cur, cost };
        return;
    }
    if (!(state & 1 << ind - 1)) {
        if (state_dis[ind] != inf)
            dfs(state, cur | 1 << ind - 1, cost + state_dis[ind], ind + 1);
        dfs(state, cur, cost, ind + 1);
    } else dfs(state, cur | 1 << ind - 1, cost, ind + 1);
}

void preprocess() {
    for (int i = 0; i < N; ++i)
        nxt[0][++n_next[0]] = { 1 << i, 0 };
    for (int s = 1; s < S; ++s) {
        memset(state_dis, 0x3f, sizeof(state_dis));
        const int copy = s;
        for (int i = 1; i <= N; ++i) {
            if (s & 1)
                for (int j = 1; j <= N; ++j)
                    state_dis[j] = min(dis[i][j], state_dis[j]);
            s >>= 1;
        }
        s = copy;
        dfs(s, 0, 0, 0);
    }
}

ll dp[maxn][maxs];

void solveDp() {
    memset(dp, 0x3f, sizeof(dp));
    dp[0][0] = 0;
    for (int i = 0; i < N; ++i) {
        for (int fr = 0; fr < S; ++fr) {
            if (dp[i][fr] == infll)
                continue;
            for (int j = 1; j <= n_next[fr]; ++j) {
                const int des = nxt[fr][j].first;
                dp[i + 1][des] = min(dp[i][fr] + (ll)i * nxt[fr][j].second, dp[i + 1][des]);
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
    input();
    preprocess();
    solveDp();
    cout << dp[N][S - 1];

    #ifndef TEST
    while (true);
    #endif

    return 0;
}