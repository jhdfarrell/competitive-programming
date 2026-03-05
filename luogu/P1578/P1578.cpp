#include <cstdio>
#include <algorithm>
using namespace std;

const int maxn = 5007;

struct Point {
    int x, y;
};

int n, L, W, n_x, n_y, ans, xs[maxn], ys[maxn], scor[maxn][maxn], cnt[maxn];
Point pt[maxn];

int main() {
    scanf("%d%d%d", &L, &W, &n);
    for (int i = 1, x, y; i <= n; i++) {
        scanf("%d%d", &x, &y);
        xs[++n_x] = x;
        ys[++n_y] = y;
        pt[i].x = x, pt[i].y = y;
    }
    ys[++n_y] = 0;
    ys[++n_y] = W;
    xs[++n_x] = 0;
    xs[++n_x] = L;
    sort(xs + 1, xs + n_x + 1);
    n_x = unique(xs + 1, xs + n_x + 1) - xs - 1;
    sort(ys + 1, ys + n_y + 1);
    n_y = unique(ys + 1, ys + n_y + 1) - ys - 1;
    for (int i = 1; i < n_y; i++)
        ans = max(ans, (ys[i + 1] - ys[i]) * L);
    scor[1][++cnt[1]] = 0;
    scor[1][++cnt[1]] = W;
    scor[n_x][++cnt[n_x]] = 0;
    scor[n_x][++cnt[n_x]] = W;
    for (int i = 1, ord; i <= n; i++) {
        ord = lower_bound(xs + 1, xs + n_x + 1, pt[i].x) - xs;
        scor[ord][++cnt[ord]] = pt[i].y;
    }

    for (int i = 1; i < n_x; i++) {
        for (int j = 1; j <= cnt[i]; j++) {
            bool flag = false;
            int up = 0, down = W;
            for (int k = i + 1; k <= n_x; k++) {
                for (int p = 1; p <= cnt[k]; p++) {
                    ans = max(ans, (down - up) * (xs[k] - xs[i]));
                    if (scor[k][p] <= up || scor[k][p] >= down)
                        continue;
                    if (scor[k][p] >= scor[i][j]) {
                        down = scor[k][p];
                    } else {
                        up = scor[k][p];
                    }
                    // printf("%d %d %d %d, up: %d, down: %d, ans: %d\n", xs[i], scor[i][j], xs[k], scor[k][p], up, down, ans);
                }
                for (int p = 1; p <= cnt[k]; p++) {
                    ans = max(ans, (down - up) * (xs[k] - xs[i]));
                    if (scor[k][p] <= up || scor[k][p] >= down)
                        continue;
                    if (scor[k][p] > scor[i][j]) {
                        down = scor[k][p];
                    } else {
                        up = scor[k][p];
                    }
                    // printf("%d %d %d %d, up: %d, down: %d, ans: %d\n", xs[i], scor[i][j], xs[k], scor[k][p], up, down, ans);
                }
            }
        }
    }

    for (int i = 2; i <= n_x; i++) {
        for (int j = 1; j <= cnt[i]; j++) {
            bool flag = false;
            int up = 0, down = W;
            for (int k = i - 1; k >= 1; k--) {
                for (int p = 1; p <= cnt[k]; p++) {
                    ans = max(ans, (down - up) * (xs[i] - xs[k]));
                    if (scor[k][p] <= up || scor[k][p] >= down)
                        continue;
                    if (scor[k][p] >= scor[i][j]) {
                        down = scor[k][p];
                    } else {
                        up = scor[k][p];
                    }
                    // printf("%d %d %d %d, up: %d, down: %d, ans: %d\n", xs[i], scor[i][j], xs[k], scor[k][p], up, down, ans);
                }
                for (int p = 1; p <= cnt[k]; p++) {
                    ans = max(ans, (down - up) * (xs[i] - xs[k]));
                    if (scor[k][p] <= up || scor[k][p] >= down)
                        continue;
                    if (scor[k][p] > scor[i][j]) {
                        down = scor[k][p];
                    } else {
                        up = scor[k][p];
                    }
                    // printf("%d %d %d %d, up: %d, down: %d, ans: %d\n", xs[i], scor[i][j], xs[k], scor[k][p], up, down, ans);
                }
            }
        }
    }

    printf("%d", ans);

#ifndef ONLINE_JUDGE
    system("PAUSE");
#endif

    return 0;
}