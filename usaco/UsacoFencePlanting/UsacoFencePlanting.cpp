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

constexpr int maxn = 100010;

class Unions {
private:
    int fa[maxn];
    int bounds[maxn][4];
public:
    inline void init(const int n) {
        for (int i = 1; i <= n; ++i)
            fa[i] = i;
    }
    inline void initBound(const int i, const int x, const int y) {
        bounds[i][0] = bounds[i][1] = x;
        bounds[i][2] = bounds[i][3] = y;
    }
    int find(const int x) {
        return fa[x] == x ? x : fa[x] = find(fa[x]);
    }
    inline void merge(const int x, const int y) {
        bounds[find(y)][0] = min(bounds[find(y)][0], bounds[find(x)][0]);
        bounds[find(y)][1] = max(bounds[find(y)][1], bounds[find(x)][1]);
        bounds[find(y)][2] = min(bounds[find(y)][2], bounds[find(x)][2]);
        bounds[find(y)][3] = max(bounds[find(y)][3], bounds[find(x)][3]);
        fa[find(x)] = find(y);
    }
    inline int queryAns(const int x) {
        #define b bounds[find(x)]
        return b[1] - b[0] + b[3] - b[2] << 1;
    }
}unions;

int n;

inline void input() {
    int m, x, y;
    cin >> n >> m;
    unions.init(n);
    for (int i = 1; i <= n; ++i) {
        cin >> x >> y;
        unions.initBound(i, x, y);
    }
    while (m--) {
        cin >> x >> y;
        unions.merge(x, y);
    }
}

inline void output() {
    int ans = 0x7fffffff;
    for (int i = 1; i <= n; ++i)
        ans = min(ans, unions.queryAns(i));
    cout << ans;
}

int main() {
    #ifdef FIO
    constexpr char *READ_FILE_NAME = "fenceplan.in";
    constexpr char *WRITE_FILE_NAME = "fenceplan.out";
    FILE *READ_FILE = freopen(READ_FILE_NAME, "r", stdin);
    FILE *WRITE_FILE = freopen(WRITE_FILE_NAME, "w", stdout);
    #endif

    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    input();
    output();

    #ifndef TEST
    while (true);
    #endif

    return 0;
}