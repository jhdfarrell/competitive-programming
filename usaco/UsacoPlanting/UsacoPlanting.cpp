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

int n, n_adj[maxn];

inline void input() {
    cin >> n;
    for (int i = 1, a, b; i < n; ++i) {
        cin >> a >> b;
        ++n_adj[a], ++n_adj[b];
    }
}

inline void solve() {
    int ans = 0;
    for (int i = 1; i <= n; ++i)
        ans = max(ans, n_adj[i]);
    cout << ans + 1;
}

int main() {
    #ifdef FIO
    constexpr char *READ_FILE_NAME = "planting.in";
    constexpr char *WRITE_FILE_NAME = "planting.out";
    FILE *READ_FILE = freopen(READ_FILE_NAME, "r", stdin);
    FILE *WRITE_FILE = freopen(WRITE_FILE_NAME, "w", stdout);
    #endif

    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    input();
    solve();

    #ifndef TEST
    while (true);
    #endif

    return 0;
}