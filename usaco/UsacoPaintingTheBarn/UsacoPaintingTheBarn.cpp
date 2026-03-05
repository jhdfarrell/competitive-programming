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

constexpr int maxn = 1010;

int m, k, mp[maxn][maxn];

inline void addCoat(const int x1, const int  y1, const int  x2, const int  y2) {
    ++mp[x1][y1], ++mp[x2 + 1][y2 + 1], --mp[x1][y2 + 1], --mp[x2 + 1][y1];
}

inline void addUp() {
    for (int i = 1; i < maxn; ++i)
        for (int j = 1; j < maxn; ++j)
            mp[i][j] += mp[i - 1][j] + mp[i][j - 1] - mp[i - 1][j - 1];
}

inline void input() {
    cin >> m >> k;
    int x1, y1, x2, y2;
    while (m--) {
        cin >> x1 >> y1 >> x2 >> y2;
        ++x1, ++y1, ++x2, ++y2;
        addCoat(x1, y1, x2 - 1, y2 - 1);
    }
}

inline void solve() {
    int ans = 0;
    // for (int i = 1; i < 10;++i) { for (int j = 1; j < 10;++j)cout << mp[i][j] << ' ';cout << '\n'; }
    for (int i = 1; i < maxn; ++i)
        for (int j = 1; j < maxn; ++j)
            ans += (mp[i][j] == k);
    cout << ans;
}

int main() {
    #ifdef FIO
    constexpr char *READ_FILE_NAME = "paintbarn.in";
    constexpr char *WRITE_FILE_NAME = "paintbarn.out";
    FILE *READ_FILE = freopen(READ_FILE_NAME, "r", stdin);
    FILE *WRITE_FILE = freopen(WRITE_FILE_NAME, "w", stdout);
    #endif
    
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    input();
    addUp();
    solve();

    #ifndef TEST
    while (true);
    #endif

    return 0;
}