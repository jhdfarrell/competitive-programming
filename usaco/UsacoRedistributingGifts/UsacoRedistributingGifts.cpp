#include <iostream>
#include <cstring>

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

constexpr int maxn = 505;

int n;
int ord[maxn][maxn];
bool reachable[maxn][maxn];

inline void input() {
    int inp;
    cin >> n;
    for (int i = 1; i <= n; ++i) {
        bool flag = true;
        for (int j = 1; j <= n; ++j) {
            cin >> inp;
            ord[i][j] = inp;
            if (flag) reachable[i][inp] = true;
            if (inp == i) flag = false;
        }
    }
}

inline void floyd() {
    for (int k = 1; k <= n; ++k)
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= n; ++j)
                reachable[i][j] |= reachable[i][k] & reachable[k][j];
}

inline void output() {
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            if (reachable[ord[i][j]][i]) {
                cout << ord[i][j] << '\n';
                break;
            }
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
    input(); floyd(); output();

    #ifndef TEST
    while (true);
    #endif

    return 0;
}