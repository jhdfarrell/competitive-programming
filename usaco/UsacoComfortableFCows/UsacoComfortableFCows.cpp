#include <iostream>
#include <map>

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

constexpr int maxxy = 3010;

constexpr int mvs[4][2] = { {1,0},{0,1},{-1,0},{0,-1} };

map<pair<int, int>, int> mp;

inline void dfs(const int x, const int y, const bool placed, int &ans) {
    int adj = 0, blank;
    for (int mv = 0; mv < 4; ++mv) {
        const int nx = x + mvs[mv][0], ny = y + mvs[mv][1];
        if (mp[{nx, ny}]) ++adj;
        else blank = mv;
    }
    if (adj == 3) {
        const int nx = x + mvs[blank][0], ny = y + mvs[blank][1];
        ++ans;
        mp[{nx, ny}] = 2;
        dfs(nx, ny, true, ans);
    }
    for (int mv = 0; mv < 4; ++mv) {
        const int nx = x + mvs[mv][0], ny = y + mvs[mv][1];
        if (placed && mp[{nx, ny}]) dfs(nx, ny, false, ans);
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
    int n, x, y, ans = 0;
    cin >> n;
    while (n--) {
        cin >> x >> y;
        if (!mp[{x, y}]) {
            mp[{x, y}] = 1;
            dfs(x, y, true, ans);
        } else --ans, mp[{x, y}] = 1;
        cout << ans << '\n';
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}