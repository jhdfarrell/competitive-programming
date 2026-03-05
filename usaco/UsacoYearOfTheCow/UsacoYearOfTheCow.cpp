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

constexpr int maxn = 65536 + 10;

int cows[maxn], diff[maxn];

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
    int n, k, ans = 0;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i) {
        cin >> cows[i];
        cows[i] = cows[i] / 12 + 1;
    }
    sort(cows + 1, cows + n + 1);
    n = unique(cows + 1, cows + n + 1) - cows - 1;
    for (int i = 1; i <= n; ++i) {
        diff[i] = cows[i] - cows[i - 1] - 1;
        ans += diff[i];
    }
    sort(diff + 1, diff + n + 1, greater<int>());
    for (int i = 1; i < k; ++i)
        ans -= diff[i];
    cout << (ans + n) * 12;

    #ifndef TEST
    main();
    while (true);
    #endif

    return 0;
}