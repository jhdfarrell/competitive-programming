#include <iostream>
#include <cstdio>
#include <cstring>
#include <vector>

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
#define int ll

using namespace std;

#ifdef DEBUG
constexpr bool debug = true;
#else
constexpr bool debug = false;
#endif

constexpr int maxn = 101, inf = 0x1fffffff;

int n, m, interv[maxn][maxn], dis[maxn][maxn], dir_conn[maxn][maxn];

void update(vector<int> &vec, int a, int b) {
    if (!interv[a][b]) {
        vec.push_back(a);
        vec.push_back(b);
        return;
    }
    update(vec, a, interv[a][b]);
    vec.erase(--vec.end());
    update(vec, interv[a][b], b);
}

signed main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    memset(dis, 0x1f, sizeof(dis));
    memset(dir_conn, 0x1f, sizeof(dir_conn));
    cin >> n >> m;
    for (int i = 1, u, v, w; i <= m; ++i) {
        cin >> u >> v >> w;
        dis[u][v] = dis[v][u] = dir_conn[u][v] = dir_conn[v][u] = w;
    }
    int ans_sum = inf;
    vector<int> ans_ind;
    for (int k = 1; k <= n; ++k) {
        for (int i = 1; i <= n; ++i) {
            for (int j = 1; j <= n; ++j) {
                if (i == k || k == j || i == j) continue;
                int cur_sum = dir_conn[i][k] + dir_conn[k][j] + dis[j][i];
                if (cur_sum < ans_sum) {
                    ans_sum = cur_sum;
                    ans_ind.clear();
                    ans_ind.push_back(k);
                    update(ans_ind, j, i);
                }
            }
        }
        for (int i = 1; i <= n; ++i) {
            for (int j = 1; j <= n; ++j) {
                if (dis[i][k] + dis[k][j] < dis[i][j]) {
                    dis[i][j] = dis[i][k] + dis[k][j];
                    interv[i][j] = k;
                }
            }
        }
    }
    if (ans_ind.empty()) cout << "No solution.";
    else cout << ans_sum;

    #ifndef TEST
    while (true);
    #endif

    return 0;
}