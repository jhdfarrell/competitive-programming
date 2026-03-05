#include <iostream>
#include <algorithm>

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
constexpr int maxm = 5010;

int n, m, app_a[maxm], app_b[maxm];
ll diff[maxm << 1];

inline void input() {
    int a, b;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i) {
        cin >> a >> b;
        ++app_a[a], ++app_b[b];
    }
}

inline void initDiff() {
    for (int i = 0; i <= m; ++i)
        for (int j = 0; j <= m; ++j)
            diff[i + j] += (ll)app_a[i] * app_a[j],
            diff[i + j + 1] -= (ll)app_b[i] * app_b[j];
}

inline void output() {
    cout << diff[0] << '\n';
    for (int i = 1; i <= m << 1; ++i)
        cout << (diff[i] += diff[i - 1]) << '\n';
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
    input();
    initDiff();
    output();

    #ifndef TEST
    while (true);
    #endif

    return 0;
}