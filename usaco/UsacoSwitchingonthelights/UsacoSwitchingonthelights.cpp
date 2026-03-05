#include <iostream>
#include <vector>
#include <utility>

#ifdef ONLINE_JUDGE
#define TEST
#else
#define TEST
#endif

#ifdef TEST
#define FIO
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

constexpr int maxn = 110;
int n;
vector<pair<int,int>> triggs[maxn][maxn];

inline void input() {
    int m, x, y, a, b;
    cin >> n >> m;
    while (m--) {
        cin >> x >> y >> a >> b;
        triggs[x][y].push_back({ a,b });
    }
}

bool vis[maxn][maxn], adj[maxn][maxn], lighten[maxn][maxn];
int mvs[4][2] = { {0,1},{0,-1},{1,0},{-1,0} };
inline bool valid(const int x, const int y) {
    return x > 0 && y > 0 && x <= n && y <= n;
}
void dfs(const int x, const int y) {
    vis[x][y] = true;
    for (auto i : triggs[x][y]) {
        lighten[i.first][i.second] = true;
        if (adj[i.first][i.second] && !vis[i.first][i.second] && valid(i.first, i.second))
            dfs(i.first, i.second);
    }
    for (int mv = 0; mv < 4; ++mv) {
        const int nx = x + mvs[mv][0], ny = y + mvs[mv][1];
        adj[nx][ny] = true;
        if (!vis[nx][ny] && lighten[nx][ny] && valid(nx, ny))
            dfs(nx, ny);
    }
}
inline int count() {
    int rtn = 0;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            rtn += lighten[i][j];
    return rtn;
}

int main() {
    #ifdef FIO
    constexpr char *READ_FILE_NAME = "lightson.in";
    constexpr char *WRITE_FILE_NAME = "lightson.out";
    FILE *READ_FILE = freopen(READ_FILE_NAME, "r", stdin);
    FILE *WRITE_FILE = freopen(WRITE_FILE_NAME, "w", stdout);
    #endif
    
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    input();
    lighten[1][1] = true;
    dfs(1, 1);
    cout << count();

    #ifndef TEST
    while (true);
    #endif

    return 0;
}