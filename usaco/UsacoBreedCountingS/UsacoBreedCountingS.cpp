#include <iostream>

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

constexpr int maxn = 100010;

int brd[3][maxn];

inline void query(const int a, const int b) {
    for (int i = 0; i < 2; ++i)
        cout << brd[i][b] - brd[i][a - 1] << ' ';
    cout << brd[2][b] - brd[2][a - 1] << '\n';
}
inline void input() {
    int n, m, a, b;
    cin >> n >> m;
    for (int i = 1, a; i <= n; ++i) {
        cin >> a;
        for (int j = 0; j < 3; ++j)
            brd[j][i] = brd[j][i - 1];
        ++brd[a - 1][i];
    }
    while (m--) {
        cin >> a >> b;
        query(a, b);
    }
}

int main() {
    #ifdef FIO
    constexpr char *READ_FILE_NAME = "bcount.in";
    constexpr char *WRITE_FILE_NAME = "bcount.out";
    FILE *READ_FILE = freopen(READ_FILE_NAME, "r", stdin);
    FILE *WRITE_FILE = freopen(WRITE_FILE_NAME, "w", stdout);
    #endif
    
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    input();

    #ifndef TEST
    while (true);
    #endif

    return 0;
}