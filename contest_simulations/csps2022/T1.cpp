#include <cstdio>
#include <vector>
#include <algorithm>
#include <cstring>
using namespace std;
typedef long long ll;

// #define FIO
constexpr bool submit = true;

constexpr int maxn = 2510, inf = 0x3f3f3f3f;

int n, m, k, dis[maxn][maxn];
ll score[maxn];
vector<int> conn[maxn];

void read(int &rtn) {
    char c = getchar();
    rtn = 0;
    while (c < '0' || c > '9')
        c = getchar();
    while (c >= '0' && c <= '9')
        rtn = (rtn << 3) + (rtn << 1) + c - 48, c = getchar();
}

void read(ll &rtn) {
    char c = getchar();
    rtn = 0LL;
    while (c < '0' || c > '9')
        c = getchar();
    while (c >= '0' && c <= '9')
        rtn = (rtn << 3) + (rtn << 1) + c - 48, c = getchar();
}

ll ans;
bool vis[maxn];
int places[5];
void dfs(int ind) {
    if (ind == 6) {
        if (dis[1][places[5]] <= k)
            // printf("%d %d %d %d %d\n", places[2], places[3], places[4], places[5], score[places[2]] + score[places[3]] + score[places[4]] + score[places[5]]),
            ans = max(score[places[2]] + score[places[3]] + score[places[4]] + score[places[5]], ans);
        return;
    }
    for (int v : conn[places[ind - 1]]) {
        if (vis[v]) continue;
        places[ind] = v;
        vis[v] = true;
        dfs(ind + 1);
        vis[v] = false;
    }
}

int main() {
    #ifdef FIO
    freopen("./holiday/holiday3.in", "r", stdin);
    freopen("./holiday/my.out", "w", stdout);
    #endif

    read(n), read(m), read(k);
    ++k;
    for (int i = 2; i <= n; ++i)
        read(score[i]);
    memset(dis, 0x3f, sizeof(dis));
    for (int i = 1, u, v; i <= m; ++i)
        read(u), read(v), dis[u][v] = dis[v][u] = 1;
    if (k != 1) {
        for (int v = 1; v <= n; ++v) {
            for (int i = 1; i <= n; ++i) {
                if (dis[i][v] > k)
                    continue;
                for (int j = 1; j <= n; ++j)
                    dis[i][j] = dis[j][i] = min(dis[i][j], dis[i][v] + dis[v][j]);
            }
        }
    }
    for (int i = 1; i <= n; ++i)
        for (int j = i + 1; j <= n; ++j)
            if (dis[i][j] <= k)
                conn[i].push_back(j), conn[j].push_back(i);
    places[1] = 1;
    dfs(2);
    printf("%lld", ans);

    #ifndef FIO
    while (!submit);
    #endif
    return 0;
}