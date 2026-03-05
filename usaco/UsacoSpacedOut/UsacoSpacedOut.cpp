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

constexpr int maxn = 10;

constexpr int max(const int a, const int b) {
    return a > b ? a : b;
}

int n;
bool mp[maxn][maxn], row_arrgs[1 << maxn][maxn], col_arrgs[1 << maxn - 1][maxn];
int cont[maxn][maxn];

int cur[maxn];
void generateArranges(const int i, bool arrgs[][maxn], int &cnt) {
    if (!i) {
        for (int j = 0; j < n; ++j)
            arrgs[cnt][j] = cur[j];
        ++cnt;
    } else {
        cur[i - 1] = 0; generateArranges(i - 1, arrgs, cnt);
        cur[i - 1] = 1; generateArranges(i - 1, arrgs, cnt);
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
    cin >> n;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            cin >> cont[i][j];
    
    int n_row_arrgs = 0; generateArranges(n, row_arrgs, n_row_arrgs);
    int n_col_arrgs = 0; generateArranges(n - 1, col_arrgs, n_col_arrgs);

    int ans = 0;
    for (int row_arrg = 0; row_arrg < n_row_arrgs; ++row_arrg) {
        for (int col_arrg = 0; col_arrg < n_col_arrgs; ++col_arrg) {
            bool legal = true;
            int cur = 0;
            for (int i = 0; i < n; ++i) {
                mp[0][i] = row_arrgs[row_arrg][i];
                cur += (mp[0][i] ? cont[0][i] : 0);
            }
            for (int i = 1; i < n; ++i) {
                mp[i][0] = col_arrgs[col_arrg][i - 1];
                cur += (mp[i][0] ? cont[i][0] : 0);
            }
            for (int r = 1; r < n && legal; ++r) {
                for (int c = 1; c < n && legal; ++c) {
                    const int sur = mp[r - 1][c - 1] + mp[r][c - 1] + mp[r - 1][c];
                    if (sur == 1) mp[r][c] = 1, cur += cont[r][c];
                    else if (sur == 2) mp[r][c] = 0;
                    else legal = false;
                }
            }
            // if (row_arrg == 3 && col_arrg == 2)
                // cout << "";
            if (legal) ans = max(ans, cur);
        }
    }
    cout << ans;

    #ifndef TEST
    while (true);
    #endif

    return 0;
}