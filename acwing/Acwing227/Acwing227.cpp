#include <cmath>
#include <cstring>
#include <iostream>
#include <string>
#ifndef ONLINE_JUDGE
#define DEBUG
#endif

using namespace std;

constexpr int maxn = 310;
constexpr double err = 0.00001;

bool multi, freed[maxn];
int x[maxn], a[maxn][maxn];
double dirty_a[maxn][maxn];

constexpr double mod7(const double a) {
    return a - floor(a / 7.0) * 7.0;
}

inline int dtn(string &str) {
    if (str == "SUN")
        return 0;
    else if (str == "MON")
        return 1;
    else if (str == "TUE")
        return 2;
    else if (str == "WED")
        return 3;
    else if (str == "THU")
        return 4;
    else if (str == "FRI")
        return 5;
    else if (str == "SAT")
        return 6;
    cerr << "wrong input" << '\n';
    return -1;
}

inline void gje(int n, int m) {
    memset(freed, 0, sizeof(freed));
    memset(x, 0, sizeof(x));

    multi = false;
    for (int row = 1; row <= n; ++row) {
        #ifdef DEBUG
        cout << "\ndirty_a: " << row << '\n';
        for (int i = 1; i <= m; ++i) {
            for (int j = 1; j <= n + 1; ++j)
                cout << dirty_a[i][j] << ' ';
            cout << '\n';
        }
        #endif

        if (row > m) {
            multi = freed[row] = true;
            x[row] = 3;
            continue;
        }
        for (int i = row; i <= m; ++i) {
            if (fabs(dirty_a[i][row]) > err) {
                swap(dirty_a[row], dirty_a[i]);
                break;
            }
        }
        if (fabs(dirty_a[row][row]) > err) {
            for (int i = 1; i <= m; ++i) {
                if (i == row)
                    continue;
                double rate = dirty_a[i][row] / dirty_a[row][row];
                for (int j = row; j <= n + 1; ++j)
                    dirty_a[i][j] -= dirty_a[row][j] * rate;
                dirty_a[i][n + 1] = mod7(dirty_a[i][n + 1]);
            }
        } else {
            multi = freed[row] = true;
            x[row] = 3;
        }
    }
}

inline bool getX(int n, int m) {
    for (int row = 1; row <= n; ++row) {
        if (x[row])
            continue;

        double b = dirty_a[row][n + 1];
        for (int col = row + 1; col <= n; ++col)
            b = mod7(b - dirty_a[row][col] * x[col]);

        b /= dirty_a[row][row];

        int c = b;
        if (fabs(c + 1 - b) < fabs(c - b))
            ++c;
        else if (fabs(c - 1 - b) < fabs(c - b))
            --c;
        
        if (fabs(c - b) > err)
            return false;
        
        c = mod7(c);
        
        for (int t = 3; t <= 9; ++t) {
            if ((t >= 7 ? t - 7 : t) == c) {
                x[row] = t;
                break;
            }
        }
        if (!x[row])
            return false;
    }
    return true;
}

inline bool checkValid(int n, int m) {
    for (int row = 1; row <= m; ++row) {
        int sum = 0;
        for (int col = 1; col <= n; ++col)
            sum = (sum + a[row][col] * x[col]) % 7 + 7;
        if (sum % 7 != a[row][n + 1])
            return false;
    }
    return true;
}

int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    #endif

    int n, m, k, comp;
    string st_str, ed_str;

    while (true) {
        cin >> n >> m;
        if (!n && !m)
            break;

        for (int row = 1; row <= m; ++row) {
            memset(a[row], 0, sizeof(a[row]));
            memset(dirty_a[row], 0, sizeof(dirty_a[row]));

            cin >> k >> st_str >> ed_str;

            for (int i = 1; i <= k; ++i) {
                cin >> comp;
                ++a[row][comp], ++dirty_a[row][comp];
            }
            dirty_a[row][n + 1] = a[row][n + 1] = (dtn(ed_str) - dtn(st_str) + 1 + 7) % 7;
        }

        gje(n, m);
        #ifdef DEBUG
        cout << "\ndirty_a:\n";
        for (int i = 1; i <= m; ++i) {
            for (int j = 1; j <= n + 1; ++j)
                cout << dirty_a[i][j] << ' ';
            cout << '\n';
        }
        #endif

        if (getX(n, m)) {
            #ifdef DEBUG
            cout << "\nx:\n";
            for (int i = 1; i <= n; ++i)
                cout << x[i] << ' ';
            cout << '\n';
            #endif

            if (checkValid(n, m)) {
                if (multi) {
                    cout << "Multiple solutions.\n";
                } else {
                    for (int i = 1; i <= n; ++i)
                        cout << x[i] << ' ';
                    cout << '\n';
                }
            } else cout << "Inconsistent data.\n";
        } else {
            #ifdef DEBUG
            cout << "\nx:\n";
            for (int i = 1; i <= n; ++i)
                cout << x[i] << ' ';
            cout << '\n';
            #endif

            cout << "Inconsistent data\n";
        }
    }

    #ifndef ONLINE_JUDGE
    while (true);
    #endif

    return 0;
}