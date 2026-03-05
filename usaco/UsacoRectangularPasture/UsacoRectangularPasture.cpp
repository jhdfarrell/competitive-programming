#include <iostream>
#include <unordered_map>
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

constexpr int maxn = 2510;

struct Point {
    int x, y;
}pts[maxn];

int n, n_x, n_y;
int xs[maxn], ys[maxn];
int pref[maxn][maxn];
unordered_map<int, int> zip_x, zip_y;

inline void input() {
    cin >> n;
    for (int i = 1; i <= n; ++i) {
        cin >> pts[i].x >> pts[i].y;
        xs[i] = pts[i].x, ys[i] = pts[i].y;
    }
}

inline void discretize() {
    sort(xs + 1, xs + n + 1);
    sort(ys + 1, ys + n + 1);
    n_x = unique(xs + 1, xs + n + 1) - xs - 1;
    n_y = unique(ys + 1, ys + n + 1) - ys - 1;
    for (int i = 1; i <= n_x; ++i)
        zip_x[xs[i]] = i;
    for (int i = 1; i <= n_y; ++i)
        zip_y[ys[i]] = i;
}

inline void calcPrefixSum() {
    for (int i = 1; i <= n; ++i)
        ++pref[zip_x[pts[i].x]][zip_y[pts[i].y]];
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            pref[i][j] += pref[i][j - 1] + pref[i - 1][j] - pref[i - 1][j - 1];
}
inline int count(const int x1, const int y1, const int x2, const int y2) {
    return pref[x2][y2] - pref[x1 - 1][y2] - pref[x2][y1 - 1] + pref[x1 - 1][y1 - 1];
}

inline void solve() {
    ll ans = 0;
    for (int lt = 1; lt <= n; ++lt) {
        for (int rt = lt; rt <= n; ++rt) {
            const int lt_x = min(pts[lt].x, pts[rt].x);
            const int rt_x = max(pts[lt].x, pts[rt].x);
            const int up_y = max(pts[lt].y, pts[rt].y);
            const int bt_y = min(pts[lt].y, pts[rt].y);
            ans += count(zip_x[lt_x], zip_y[up_y], zip_x[rt_x], n)
                * count(zip_x[lt_x], 1, zip_x[rt_x], zip_y[bt_y]);
        }
    }
    cout << ans + 1;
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
    input(); discretize(); calcPrefixSum(); solve();

    #ifndef TEST
    while (true);
    #endif

    return 0;
}