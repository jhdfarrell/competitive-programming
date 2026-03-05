#include <iostream>
#include <string>
#include <vector>
#include <queue>

#ifdef ONLINE_JUDGE
#define TEST
#else
// #define TEST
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

constexpr int maxn = 1010;
constexpr int mvs[][2] = { {0,1},{1,0},{0,-1},{-1,0} };

class Unions {
private:
    int fa[maxn * maxn], sz[maxn * maxn];
    int find(const int n) {
        return fa[n] == n ? n : fa[n] = find(fa[n]);
    }
    inline void merge(const int a, const int b) {
        if (find(a) == find(b))
            return;
        sz[find(b)] += sz[find(a)];
        fa[find(a)] = find(b);
    }
    inline int getSize(const int n) {
        return sz[find(n)];
    }
public:
    static constexpr int code(const int x, const int y) {
        return x * maxn + y;
    }
    static int code(const vector<int> vec) {
        return code(vec[0], vec[1]);
    }
    static vector<int> decode(const int n) {
        return { n / maxn, n % maxn };
    }
    Unions() {
        for (int i = 0; i < maxn; ++i)
            for (int j = 0; j < maxn; ++j)
                fa[code(i, j)] = code(i, j), sz[code(i, j)] = 1;
    }
    vector<int> find(const int x, const int y) {
        return decode(find(code(x, y)));
    }
    inline void merge(const vector<int> a, const vector<int> b) { 
        merge(code(a[0], a[1]), code(b[0], b[1]));
    }
    inline int getSize(const int x, const int y) {
        return getSize(code(x, y));
    }
};

int n;
char mp[maxn][maxn];
Unions uns;

inline bool posValid(const int x, const int y) {
    return x > 0 && y > 0 && x <= n && y <= n;
}

inline void input() {
    cin >> n;
    for (int i = 1; i <= n; ++i) {
        string line; cin >> line;
        for (int j = 1; j <= n; ++j)
            mp[i][j] = line[j - 1];
    }
}

inline void mergeAll() {
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            if (mp[i][j] == '#')
                for (auto mv : mvs)
                    #define ni i + mv[0]
                    #define nj j + mv[1]
                    if (posValid(ni, nj) && mp[ni][nj] == '#')
                        uns.merge({ i,j }, { ni,nj });
}

inline int perimeter(const int x, const int y) {
    if (mp[x][y] == '.')
        return 0;
    int rtn = 4;
    for (auto mv : mvs)
        #define nx x + mv[0]
        #define ny y + mv[1]
        if (mp[nx][ny] == '#')
            --rtn;
    return rtn;
}

int av[maxn][maxn];
int bfs(const int x, const int y, const int s) {
    int rtn = 0;
    queue<vector<int>> que;
    que.push({ x,y });
    av[x][y] = s;
    while (!que.empty()) {
        const auto tp = que.front(); que.pop();
        const int x = tp[0], y = tp[1];
        rtn += perimeter(x, y);
        for (auto mv : mvs)
            if (av[nx][ny] != s && uns.find(x, y) == uns.find(nx, ny))
                que.push({ nx,ny }), av[nx][ny] = s;
    }
    return rtn;
}

inline void compete() {
    int ans1 = 0;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            if (mp[i][j] == '#' && uns.find(i, j) == (vector<int>) { i, j })
                ans1 = max(ans1, uns.getSize(i, j));
    int ans2 = ans1 ? 0x7fffffff : 0;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            if (mp[i][j] == '#' && uns.getSize(i, j) == ans1 && uns.find(i,j)==vector<int>({i,j}) && av[i][j] != Unions::code(uns.find(i, j)))
                ans2 = min(ans2, bfs(i, j, Unions::code(uns.find(i, j))));
    cout << ans1 << ' ' << ans2;
}

int main() {
    #ifdef FIO
    constexpr char *READ_FILE_NAME = "perimeter.in";
    constexpr char *WRITE_FILE_NAME = "perimeter.out";
    FILE *READ_FILE = freopen(READ_FILE_NAME, "r", stdin);
    FILE *WRITE_FILE = freopen(WRITE_FILE_NAME, "w", stdout);
    #endif
    
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    input();
    mergeAll();
    compete();

    #ifndef TEST
    while (true);
    #endif

    return 0;
}