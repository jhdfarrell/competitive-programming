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

constexpr int maxn = 510;

int cows[maxn][maxn];
int up[maxn][maxn], down[maxn][maxn];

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
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            cin >> cows[i][j];
            cows[i][j] = (cows[i][j] > 100 ? 2 : (cows[i][j] == 100));
            if (cows[i][j]) up[i][j] = 1 + (cows[i - 1][j] == 2 ? up[i - 1][j] : 0);
        }
    }
    for (int i = n; i; --i)
        for (int j = 1; j <= n; ++j)
            if (cows[i][j]) down[i][j] = down[i + 1][j] + 1;
    for (int i = 1; debug && i <= n; ++i) {
        for (int j = 1; j <= n; ++j)
            cout << up[i][j] << ',' << down[i][j] << ' ';
        cout << '\n';
    }
    ll ans = 0;
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            switch (cows[i][j]) {
            case 0:
                break;
            case 1:
                int min_up_l, min_down_l;
                min_up_l = min_down_l = 0x7fffffff;
                for (int cl = j; (cows[i][cl] == 2 || cl == j) && cl; --cl) {
                    min_up_l = min(min_up_l, up[i][cl]);
                    min_down_l = min(min_down_l, down[i][cl]);
                    int min_up_r, min_down_r;
                    min_up_r = min_down_r = 0x7fffffff;
                    for (int cr = j; cows[i][cr] && cr <= n; ++cr) {
                        min_up_r = min(min_up_r, up[i][cr]);
                        min_down_r = min(min_down_r, down[i][cr]);
                        ans += min(min_up_l, min_up_r) * min(min_down_l, min_down_r);
                    }
                }
                break;
            case 2:
                break;
            }
        }
    }
    cout << ans;

    #ifndef TEST
    while (true);
    #endif

    return 0;
}