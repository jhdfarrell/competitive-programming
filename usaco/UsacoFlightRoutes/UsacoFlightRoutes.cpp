#include <iostream>
#include <bitset>
#include <string>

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

constexpr int maxn = 750 + 10;

int n;
bitset<maxn> dir[maxn];

inline void input() {
    string str;
    cin >> n;
    for (int i = 1; i < n; ++i) {
        cin >> str;
        auto it = str.begin();
        for (int j = maxn - i - 1; j >= maxn - n; --j)
            dir[i][j] = *(it++) - 48;
    }
}

inline int solve() {
    int rtn = 0;
    for (int i = 1; i < n; ++i) {
        for (int j = i + 1; j <= n; ++j) {
            const int k = maxn - j;
            if (dir[i][k])
                ++rtn, dir[i] ^= dir[j];
        }
    }
    return rtn;
}

int main() {
    #ifdef FIO
    constexpr char *READ_FILE_NAME = "";
    constexpr char *WRITE_FILE_NAME = "";
    FILE *READ_FILE = freopen(READ_FILE_NAME, "r", stdin);
    FILE *WRITE_FILE = freopen(WRITE_FILE_NAME, "w", stdout);
    #endif

    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    int n;

    input();
    cout << solve();

    #ifndef TEST
    while (true);
    #endif

    return 0;
}