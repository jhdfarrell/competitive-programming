#include <iostream>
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

constexpr int maxn = 1010;

int n;
bool mp[maxn][maxn];

inline void input() {
    cin >> n;
    string line;
    for (int i = 1; i <= n; ++i) {
        cin >> line;
        for (int j = 1; j <= n; ++j)
            mp[i][j] = (line[j - 1] == 'R' ? 1 : 0);
    }
}

inline void flip(int x, int y, const int dx, const int dy) {
    for (; x <= n && y <= n; x += dx, y += dy)
        mp[x][y] = !mp[x][y];
}

inline void solve() {
    for (int i = 2; i <= n; ++i)
        if (mp[1][i] != mp[1][1])
            flip(1, i, 1, 0);
    for (int i = 2; i <= n; ++i)
        if (mp[i][1] != mp[1][1])
            flip(i, 1, 0, 1);
    int ans_x, ans_y, cnt_ans = 0;
    for (int i = 2; i <= n; ++i)
        for (int j = 2; j <= n; ++j)
            if (mp[i][j] != mp[1][1])
                ans_x = i, ans_y = j, ++cnt_ans;
    if (cnt_ans == (n - 1) * (n - 1))
        cout << 1 << ' ' << 1;
    else if (cnt_ans == n - 1) {
        for (int j = 2; j <= n; ++j) {
            int cnt = 0;
            for (int i = 2; i <= n; ++i)
                cnt += (mp[i][j] != mp[1][1]);
            if (cnt == n - 1) {
                cout << 1 << ' ' << j << '\n';
                return;
            }
        }
        for (int i = 2; i <= n; ++i) {
            int cnt = 0;
            for (int j = 2; j <= n; ++j)
                cnt += (mp[i][j] != mp[1][1]);
            if (cnt == n - 1) {
                cout << i << ' ' << 1 << '\n';
                return;
            }
        }
    } else if (cnt_ans != 1)
        cout << -1;
    else cout << ans_x << ' ' << ans_y;
}

int main() {
    #ifdef FIO
    constexpr char *READ_FILE_NAME = "leftout.in";
    constexpr char *WRITE_FILE_NAME = "leftout.out";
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