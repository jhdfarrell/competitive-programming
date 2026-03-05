#include <iostream>
#include <iomanip>
#include <cstring>
#include <cmath>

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

constexpr int min(const int a, const int b) { return a < b ? a : b; }
constexpr int max(const int a, const int b) { return a > b ? a : b; }
constexpr double max(const double a, const double b) { return a > b ? a : b; }
constexpr double round2(const double x) { return round(x * 100.0) / 100.0; }

constexpr int maxn = 2010, maxv = 310, inf = 0x3fffffff;

int N, M, V;

int A[maxn], B[maxn], dis[maxv][maxv];
double poss[maxn], dp[maxn][2];

void input() {
    memset(dis, 0x3f, sizeof(dis));
    int E, u, v, w;
    cin >> N >> M >> V >> E;
    for (int i = 1; i <= N; ++i)
        cin >> A[i];
    for (int i = 1; i <= N; ++i)
        cin >> B[i];
    for (int i = 1; i <= N; ++i)
        cin >> poss[i];
    while (E--) {
        cin >> u >> v >> w;
        dis[u][v] = dis[v][u] = min(w, dis[u][v]);
    }
}

void floyd() {
    for (int i = 1; i <= V; ++i)
        dis[i][i] = dis[0][i] = dis[i][0] = 0;
    for (int k = 1; k <= V; ++k)
        for (int i = 1; i <= V; ++i)
            for (int j = 1; j <= V; ++j)
                dis[i][j] = min(dis[i][k] + dis[k][j], dis[i][j]);
}

void calcDp() {
    for (int j = 0; j <= M; ++j)
        dp[j][0] = dp[j][1] = inf;
    dp[0][0] = dp[1][1] = 0;
    for (int i = 2; i <= N; ++i) {
        for (int j = M; ~j; --j) {
            dp[j][0] = min(dp[j][0] + dis[A[i - 1]][A[i]], dp[j][1] + dis[B[i - 1]][A[i]] * poss[i - 1] + dis[A[i - 1]][A[i]] * (1.0 - poss[i - 1]));
            if (j) dp[j][1] = min(
                dp[j - 1][0] + dis[A[i - 1]][A[i]] * (1.0 - poss[i]) + dis[A[i - 1]][B[i]] * poss[i],
                dp[j - 1][1]
                + (dis[A[i - 1]][A[i]] * (1.0 - poss[i]) + dis[A[i - 1]][B[i]] * poss[i]) * (1.0 - poss[i - 1])
                + (dis[B[i - 1]][A[i]] * (1.0 - poss[i]) + dis[B[i - 1]][B[i]] * poss[i]) * poss[i - 1]
                );
            else dp[j][1] = inf;
            if (debug) cout << i << ',' << j << ' ' << dis[A[i - 1]][A[i]] << ',' << dis[A[i - 1]][B[i]] << ',' << dis[B[i - 1]][A[i]] << ',' << dis[B[i - 1]][B[i]] << ' ' << dp[j][0] << ',' << dp[j][1] << '\n';
        }
    }
}

void output() {
    double ans = inf;
    for (int i = 0; i <= M; ++i)
        ans = min(min(dp[i][0], dp[i][1]), ans);
    cout << fixed << setprecision(2) << round2(ans);
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    input(); floyd(); calcDp(); output();

    #ifndef TEST
    while (true);
    #endif

    return 0;
}