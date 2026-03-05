#include <iostream>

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

constexpr int maxn = 300005;

int h[maxn], stk[maxn];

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
    int n, top = 0;
    ll ans = 0;

    cin >> n;
    for (int i = 1; i <= n; ++i) {
        cin >> h[i];

        while (top && h[stk[top]] < h[i])
            ans += i - stk[top--] + 1;
        if (top) ans += i - stk[top] + 1;
        stk[++top] = i;
    }

    cout << ans;

    #ifndef TEST
    while (true);
    #endif

    return 0;
}