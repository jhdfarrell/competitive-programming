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

int n, m, f[maxn], s[maxn], occup[maxn], ans[maxn];

inline void input() {
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> f[i] >> s[i];
}

inline void update(const int x, int &ans) {
    if (!occup[f[x]])
        occup[f[x]] = x;
    else if (occup[f[x]] > x) {
        const int v = occup[f[x]];
        occup[f[x]] = x;
        update(v, ans);
    } else if (!occup[s[x]])
        occup[s[x]] = x;
    else if (occup[s[x]] > x) {
        const int v = occup[s[x]];
        occup[s[x]] = x;
        update(v, ans);
    } else --ans;
}
inline void solve() {
    for (int i = n; i; --i)
        update(i, ans[i] = ans[i + 1] + 1);
    for (int i = 1; i <= n; ++i)
        cout << ans[i] << '\n';
}

int main() {
    #ifdef FIO
    constexpr char *READ_FILE_NAME = "cereal.in";
    constexpr char *WRITE_FILE_NAME = "cereal.out";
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