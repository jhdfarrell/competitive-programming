#include <iostream>
#include <cstring>
#define reg register

using namespace std;

constexpr int maxn = 100000 + 2;
constexpr int maxm = 5 + 2;
constexpr int inf = 0x7fffffff;
constexpr int mlg = 18;

// rk[i][j] is row_i col_j input
// app[i][j] is where j exist in row_i
// dp[k][i][j] represent where min can j ITSELF be at row_i after 2^k jumps IN TERMS OF row_i LANGUAGE
// dpn[k][i][j] represent where min can j ITSELF be at row_i after 2^k-1 jumps IN TERMS OF row_i LANGUAGE
int rk[maxm][maxn], app[maxm][maxn], dp[mlg][maxm][maxn];

inline int read() {
    reg int rtn = 0;
    reg char c;
    c = getchar();
    for (; c < '0' || c > '9'; c = getchar());
    for (; c >= '0' && c <= '9'; c = getchar())
        rtn = rtn * 10 + c - '0';
    return rtn;
}

int main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0);
    cout.tie(0);
#endif

    reg int n, m, q, i, j, k, p, x, y, flag, step, tm;
    reg int st[maxm], ed[maxm], mn[maxm];
    reg int *pt1, *pt2, *pt4, *pt5, *pt6;

    // input
    n = read();
    m = read();
    for (i = 1; i <= m; ++i) {
        pt1 = rk[i];
        pt2 = app[i];
        for (j = 1; j <= n; ++j) {
            pt1[j] = read();
            pt2[pt1[j]] = j;
        }
    }

    // pre-operate
    for (i = 1; i <= m; ++i) {
        pt1 = dp[0][i];

        rk[i][n + 1] = pt2[n + 1] = n + 1;
        for (j = 0; j <= n + 1; ++j) {
            pt1[j] = n + 1;
            // cout << i << ' ' << j << ' ' << app[i][j] << '\n';
        }
    }

    // initialize
    for (i = 1; i <= m; ++i) { // row that rk[j][p] is jumping to
        pt1 = dp[0][i];

        for (j = 1; j <= m; ++j) { // row that rk[j][p] is jumping from
            tm = n + 1;
            pt4 = rk[j];
            for (p = n; p >= 1; --p) { // rk[j][p] is the original jumper
                pt1[pt4[p]] = min(pt1[pt4[p]], tm);
                tm = min(tm, app[i][pt4[p]]);
                // cout << i << ' ' << j << ' ' << p << ' ' << dp[0][i][rk[j][p]] << '\n';
            }
        }
    }

    // double
    for (k = 1; k < mlg; ++k) { // 2^k jumps
        for (i = 1; i <= m; ++i) { // row that p is jumping to
            pt1 = dp[k][i];
            pt2 = dp[k - 1][i];

            // initialize
            for (p = 1; p <= n; ++p) {
                pt1[p] = pt2[p];
            }
            for (j = 1; j <= m; ++j) { // row that p is jumping from
                pt5 = rk[j];
                pt6 = dp[k - 1][j];

                for (p = 1; p <= n; ++p) { // p is the original jumper
                    // 2^k = 2^(k-1)+2^(k-1)
                    pt1[p] = min(pt1[p], pt2[pt5[pt6[p]]]);
                    // cout << k << ' ' << i << ' ' << j << ' ' << p << ' ' << tmp1 << ' ' << tmp2 << ' ' << pt1[p] << '\n';
                }
            }
        }
    }

    // query
    q = read();
    for (; q; q--) {
        x = read();
        y = read();
        for (i = 1; i <= m; ++i) {
            st[i] = x;
            ed[i] = app[i][y];
            // cout << "bef " << st[i] << ' ' << ed[i] << '\n';
        }

        // step + 1, st[i] < ed[i]
        step = 0;
        for (k = mlg - 1; k >= 0; --k) { // 2^k jumps
            memset(mn, 0x3f, sizeof(mn));
            flag = 0;
            for (j = 1; j <= m; ++j) { // row that st[i] is jumping to
                pt1 = dp[k][j];

                for (i = 1; i <= m; ++i) { // st[i] is jumping (not original)
                    mn[j] = min(mn[j], pt1[st[i]]);
                }
                // cout << "j: " << j << " mn: " << mn[j] << " mnn: " << mnn[j] << " ed: " << ed[j] << '\n';
                if (mn[j] <= ed[j]) {
                    flag = 1;
                    break;
                }
            }
            // cout << "k: " << k << " flag: " << flag << '\n';
            if (flag) {
                // for (i = 1; i <= m; ++i)
                //     cout << st[i] << ' ';
                // cout << '\n';
                continue;
            }
            step |= (1 << k);
            for (i = 1; i <= m; ++i) {
                st[i] = rk[i][min(app[i][st[i]], mn[i])];
            }
            // for (i = 1; i <= m; ++i)
            //     cout << st[i] << ' ';
            // cout << '\n';
        }
        // check
        flag = 0;
        for (i = 1; i <= m; ++i) {
            // cout << dp[0][i][x] << ' ' << ed[i] << '\n';
            if (app[i][x] < ed[i]) {
                flag = 2;
                break;
            } else if (dp[mlg - 1][i][x] <= ed[i]) {
                flag = 1;
            }
        }
        if (flag == 1) {
            cout << step + 2 << '\n';
        } else if (flag == 2) {
            cout << "1\n";
        } else {
            cout << "-1\n";
        }
    }

#ifndef ONLINE_JUDGE
    main();
#endif

    return 0;
}