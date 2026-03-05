#include <iostream>

#ifdef ONLINE_JUDGE
#define TEST
#else
#define TEST
#endif

#ifdef TEST
// #define FIO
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

constexpr int maxn = 27;
constexpr int mvs[4][2] = { {1,0},{0,1},{-1,0},{0,-1} };
constexpr int check_mvs[8][2] = { {1,0},{0,1},{-1,0},{0,-1},{1,1},{-1,-1},{1,-1},{-1,1} };

struct Point {
    char type;
    int x, y;
};

int n;
char tic[4][4];
Point mp[maxn][maxn];

bool done[19683];
inline void construct(int x) {
    tic[3][3] = x % 3; x /= 3;
    tic[3][2] = x % 3; x /= 3;
    tic[3][1] = x % 3; x /= 3;
    tic[2][3] = x % 3; x /= 3;
    tic[2][2] = x % 3; x /= 3;
    tic[2][1] = x % 3; x /= 3;
    tic[1][3] = x % 3; x /= 3;
    tic[1][2] = x % 3; x /= 3;
    tic[1][1] = x % 3;
    for (int i = 1; i <= 3; ++i)
        for (int j = 1; j <= 3; ++j)
            tic[i][j] = (tic[i][j] == 0 ? 0 : (tic[i][j] == 1 ? 'M' : 'O'));
}
inline bool checkDfs(const int x, const int y, const int ind = 0, const int mv = 0) {
    if (ind == 2) return tic[x][y] == 'O';
    if (ind == 1) {
        if (tic[x][y] != 'O')
            return false;
        const int nx = x + check_mvs[mv][0], ny = y + check_mvs[mv][1];
        if (nx > 0 && ny > 0 && nx <= 3 && ny <= 3)
            return checkDfs(nx, ny, ind + 1, mv);
    } else {
        bool rtn = false;
        for (int mv = 0; mv < 8; ++mv) {
            const int nx = x + check_mvs[mv][0], ny = y + check_mvs[mv][1];
            if (nx > 0 && ny > 0 && nx <= 3 && ny <= 3)
                rtn |= checkDfs(nx, ny, ind + 1, mv);
        }
        return rtn;
    }
    return false;
}

inline int stateNumber() {
    int rtn = 0;
    for (int i = 1; i <= 3; ++i)
        for (int j = 1; j <= 3; ++j)
            rtn = rtn * 3 + (tic[i][j] == 0 ? 0 : (tic[i][j] == 'M' ? 1 : 2));
    return rtn;
}

int ans = 0;
bool finished[19683];
bool vis[maxn][maxn][19683];
inline void dfs(const int x, const int y) {
    const int state = stateNumber();
    
    if (vis[x][y][state]) return;
    vis[x][y][state] = true;
    
    if (done[state]) {
        if (finished[state]) return;
        finished[state] = true;
        ++ans;
        return;
    }
    
    for (int mv = 0; mv < 4; ++mv) {
        const int nx = x + mvs[mv][0], ny = y + mvs[mv][1];
        #define np mp[nx][ny]
        if (np.type == 'B' || np.type == '.')
            dfs(nx, ny);
        else if (np.type == 'M' || np.type == 'O') {
            if (!tic[np.x][np.y]) {
                tic[np.x][np.y] = np.type;
                dfs(nx, ny);
                tic[np.x][np.y] = 0;
            } else dfs(nx, ny);
        }
    }
}

int main() {
    #ifdef FIO
    constexpr char *READ_FILE_NAME = ".in";
    constexpr char *WRITE_FILE_NAME = ".out";
    FILE *READ_FILE = freopen(READ_FILE_NAME, "r", stdin);
    FILE *WRITE_FILE = freopen(WRITE_FILE_NAME, "w", stdout);
    #endif

    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    for (int id = 19683 - 1; ~id; --id) {
        construct(id);
        for (int i = 1; !done[id] && i <= 3; ++i)
            for (int j = 1; !done[id] && j <= 3; ++j)
                if (tic[i][j] == 'M')
                    done[id] = checkDfs(i, j);
    }
    
    char c[3];
    cin >> n;
    int st[2];
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            cin >> c[0] >> c[1] >> c[2];
            if (c[0] == 'B') st[0] = i, st[1] = j;
            mp[i][j].type = c[0], mp[i][j].x = c[1] - '0', mp[i][j].y = c[2] - '0';
        }
    }
    dfs(st[0], st[1]);
    cout << ans;

    #ifndef TEST
    while (true);
    #endif

    return 0;
}