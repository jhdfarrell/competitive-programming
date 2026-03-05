#include <cstdio>
#include <algorithm>
#include <vector>
#include <cstring>
using namespace std;

constexpr bool submit = true;
bool fio = false;

typedef long long ll;

void read(int &rtn) {
    char c = getchar();
    rtn = 0;
    while (c < '0' || c > '9')
        c = getchar();
    while (c >= '0' && c <= '9')
        rtn = (rtn << 3) + (rtn << 1) + c - 48, c = getchar();
}

void read(ll &rtn) {
    char c;
    rtn = 0LL;
    while (c < '0' || c > '9')
        c = getchar();
    while (c >= '0' && c <= '9')
        rtn = (rtn << 3) + (rtn << 1) + c - 48, c = getchar();
}

constexpr int maxn = 2000010, brute_force_dp_maxn = 1010, inf = 0x3f3f3f3f;

char up[maxn], bu[maxn];
int n, m, dp[brute_force_dp_maxn][brute_force_dp_maxn][2][2];

int pre[maxn];

struct TreeArray {
    int arr[maxn << 1];
    constexpr int lowbit(int x) { return x & -x; }
    void init() {
        for (int x = 1; x < (maxn << 1); ++x)
            arr[x] = 0;
    }
    void add(int x, int val) {
        for (; x < (maxn << 1); x += lowbit(x))
            arr[x] = min(arr[x], val);
    }
    int ask(int x) {
        int rtn = inf;
        for (; x; x -= lowbit(x))
            rtn = min(rtn, arr[x]);
        return rtn;
    }
} tree;

int main() {
    // fio = true;
    if (fio) freopen("./summer/summer4.in", "r", stdin), freopen("./summer/my.out", "w", stdout);

    int C, T; read(C), read(T);
    while (T--) {
        read(n), read(m);
        scanf("%s", up + 1);
        scanf("%s", bu + 1);
        if (C <= 9) {
            int mx = 0;
            for (int i = 0; i <= n; ++i) {
                dp[i][m + 1][0][1] = dp[i][m + 1][1][0] = dp[i][m + 1][1][1] = 0x3f3f3f3f;
                if (!i) continue;
                for (int j = m; ~j; --j) {
                    if (up[i] == '1' && bu[i] == '1') {
                        dp[i][j][0][1] = max(max(dp[i - 1][j][0][1], dp[i - 1][j][1][1]), 0) + 1;
                        dp[i][j][1][0] = max(max(dp[i - 1][j][1][0], dp[i - 1][j][1][1]), 0) + 1;
                        dp[i][j][1][1] = max(max(max(dp[i - 1][j][1][0], dp[i - 1][j][0][1]), dp[i - 1][j][1][1]), 0) + 2;
                    } else if (up[i] == '1' && bu[i] == '0') {
                        dp[i][j][0][1] = max(max(dp[i - 1][j][0][1], dp[i - 1][j][1][1]), 0) - 1;
                        dp[i][j][1][0] = min(max(max(dp[i - 1][j][1][0], dp[i - 1][j][1][1]), 0) + 1, max(max(dp[i - 1][j + 1][1][0], dp[i - 1][j + 1][1][1]), 0) - 1);
                        dp[i][j][1][1] = max(max(max(dp[i - 1][j][1][0], dp[i - 1][j][0][1]), dp[i - 1][j][1][1]), 0);
                    } else if (up[i] == '0' && bu[i] == '1') {
                        dp[i][j][0][1] = min(max(max(dp[i - 1][j][0][1], dp[i - 1][j][1][1]), 0) + 1, max(max(dp[i - 1][j + 1][0][1], dp[i - 1][j + 1][1][1]), 0) - 1);
                        dp[i][j][1][0] = max(max(dp[i - 1][j][1][0], dp[i - 1][j][1][1]), 0) - 1;
                        dp[i][j][1][1] = max(max(max(dp[i - 1][j][1][0], dp[i - 1][j][0][1]), dp[i - 1][j][1][1]), 0);
                    } else {
                        dp[i][j][0][1] = max(max(dp[i - 1][j][0][1], dp[i - 1][j][1][1]), 0) - 1;
                        dp[i][j][1][0] = max(max(dp[i - 1][j][1][0], dp[i - 1][j][1][1]), 0) - 1;
                        dp[i][j][1][1] = max(max(max(dp[i - 1][j][1][0], dp[i - 1][j][0][1]), dp[i - 1][j][1][1]), 0) - 2;
                    }
                    // printf("i(%d),j(%d): 0,1(%d), 1,0(%d), 1,1(%d)\n", i, j, dp[i][j][0][1], dp[i][j][1][0], dp[i][j][1][1]);
                    dp[i][j][0][1] = min(dp[i][j + 1][0][1], dp[i][j][0][1]);
                    dp[i][j][1][0] = min(dp[i][j + 1][1][0], dp[i][j][1][0]);
                    dp[i][j][1][1] = min(dp[i][j + 1][1][1], dp[i][j][1][1]);
                }
                mx = max(max(max(dp[i][0][0][1], dp[i][0][1][0]), dp[i][0][1][1]), mx);
            }
            printf("%d\n", mx);
        } else if (C <= 13) {
            int mn = 0, ans = 0;
            for (int i = 1; i <= n; ++i) {
                if (up[i] != bu[i] && T == 4)
                    while (1);
                pre[i] = pre[i - 1] + (up[i] == '1' ? 2 : -1);
                mn = min(pre[i], mn);
                ans = max(pre[i] - mn, ans);
            }
            printf("%d\n", ans);
        } else if (C <= 15) {
            // vector<pair<bool, int>> compressed;
            // for (int i = 1; i <= n; ++i) {
            //     if (up[i] == up[i - 1] && i > 1)
            //         ++compressed[compressed.size() - 1].second;
            //     else compressed.push_back({ up[i] == '1', 1 });
            // }
            // n = compressed.size();

            // tree.init();
            // int white = -1, black = 0, ans = 0;
            // for (int i = n - 1; ~i; --i) {
            //     black += compressed[i].second, ++white;
            //     // tree.add(max(m - (black - white) + 1, 1), black - white);
            //     // ans = max(black - white - tree.ask(black - white + 1) - (m << 1), ans);
            //     if (black - white >= m)
            //         ans = max(black - white - (m << 1), ans);
            // }
            // printf("%d\n", ans);
        } else if (C <= 17) {
            
        } else if (C <= 19) {
            
        }
    }

    if (!submit && !fio) while (1);
    return 0;
}