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

int n, m, c;
int cows[maxn];

inline void input() {
    cin >> n >> m >> c;
    for (int i = 1; i <= n; ++i)
        cin >> cows[i];
    sort(cows + 1, cows + n + 1);
}

inline bool check(const int mx_wait) {
    int cur = 1, bus;
    for (bus = 0; cur <= n && bus < m; ++bus) {
        const int earliest = cur;
        do ++cur; while (cows[cur] - cows[earliest] <= mx_wait && cur - earliest < c);
    }
    return bus <= m && cur > n;
}

inline int solve() {
    int lt = 0, rt = 1000000000 - 1, mid;
    while (lt <= rt) {
        mid = lt + rt >> 1;
        if (check(mid))
            rt = mid - 1;
        else lt = mid + 1;
    }
    return rt + 1;
}

int main() {
    #ifdef FIO
    constexpr char *READ_FILE_NAME = "convention.in";
    constexpr char *WRITE_FILE_NAME = "convention.out";
    FILE *READ_FILE = freopen(READ_FILE_NAME, "r", stdin);
    FILE *WRITE_FILE = freopen(WRITE_FILE_NAME, "w", stdout);
    #endif
    
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    input();
    cout << solve();

    #ifndef TEST
    while (true);
    #endif

    return 0;
}