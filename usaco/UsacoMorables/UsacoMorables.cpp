#include <iostream>
#include <bits/stdc++.h>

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

using namespace std;

constexpr int maxm = 300010;
constexpr int maxk = 5;

bool all_even[maxm], all_odd[maxm];
int a[maxm][maxk];
string out[maxm];

int main() {
    // constexpr char *READ_FILE_NAME = "";
    // constexpr char *WRITE_FILE_NAME = "";

    #ifdef FIO
    FILE *READ_FILE = freopen(READ_FILE_NAME, "r", stdin);
    FILE *WRITE_FILE = freopen(WRITE_FILE_NAME, "w", stdout);
    #endif
    
    #ifdef DEBUG
    constexpr bool debug = true;
    #else
    constexpr bool debug = false;
    #endif

    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    int T;

    cin >> T;
    while (T--) {
        int n, m, k, N;

        cin >> n >> m >> k;
        N = n;
        for (int i = 1; i <= m; ++i) {
            all_odd[i] = true, all_even[i] = true;
            for (int j = 1; j <= k; ++j) {
                cin >> a[i][j];
                if (a[i][j] & 1)
                    all_even[i] = false;
                else all_odd[i] = false;
            }
            sort(a[i] + 1, a[i] + k + 1);
            out[i] = (a[i][k] & 1 ? "Odd" : "Even");
            if (all_odd[i] || all_even[i])
                n += a[i][1];
            int j;
            for (j = k; j >= 1; --j) {
                if (a[i][j] & 1 && out[i] == "Even") {
                    n -= a[i][j];
                    break;
                } else if (!(a[i][j] & 1) && out[i] == "Odd") {
                    n -= a[i][j];
                    break;
                }
            }
        }

        if (n > 0) {
            int cur_n = N;
            for (int i = 1; i <= m; ++i) {
                int nw_n;
                if (out[i] == "Even") {
                    cout << (i < m ? "Even " : "Even");
                    if (all_even[i])
                        cur_n += a[i][1];
                    for (int j = k; j >= 1; --j) {
                        if (!(a[i][j] & 1)) {
                            cur_n -= a[i][j];
                            break;
                        }
                    }
                    continue;
                }
                out[i] = "Even";
                nw_n = n;
                for (int j = k; j >= 1; --j) {
                    if (!(a[i][j] & 1)) {
                        nw_n = n + a[i][j];
                        break;
                    }
                }
                for (int j = k; j >= 1; --j) {
                    if (a[i][j] & 1) {
                        nw_n -= a[i][j];
                        break;
                    }
                }
                cout << n << ' ' << nw_n << '\n';
                if (nw_n > 0 && cur_n - (n - nw_n) > 0) {
                    if (all_even[i])
                        cur_n += a[i][1];
                    n = nw_n;
                    cur_n -= (n - nw_n);
                    cout << (i < m ? "Even " : "Even");
                } else {
                    if (all_odd[i])
                        cur_n += a[i][1];
                    cur_n -= (n - nw_n);
                    cout << (i < m ? "Odd " : "Odd");
                }
            }
            cout << '\n';
        } else cout << "-1\n";
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}