#include <cstdio>
#include <cstring>
#define reg register

using namespace std;

constexpr int maxn = 200010;

inline int read() {
    reg int rtn = 0;
    reg char c;
    for (c = getchar(); c < '0' || c > '9'; c = getchar());
    for (; c >= '0' && c <= '9'; c = getchar())
        rtn = (rtn << 3) + (rtn << 1) + c - 48;
    return rtn;
}

int a[maxn];
int nxtOdd[maxn], nxtEven[maxn];
int lstOdd[maxn], lstEven[maxn];

int main() {
    memset(nxtOdd, 0x3f, sizeof(nxtOdd));
    memset(nxtEven, 0x3f, sizeof(nxtEven));

    reg int n, m, k;
    n = read(); m = read(); k = read();
    for (reg int i = 1; i <= n; ++i) {
        a[i] = read();
        if (i & 1) {
            lstOdd[a[i]] = nxtOdd[lstOdd[a[i]]] = i;
            nxtOdd[lstEven[a[i]]] = i;
        } else {
            lstEven[a[i]] = nxtEven[lstEven[a[i]]] = i;
            nxtEven[lstOdd[a[i]]] = i;
        }
    }

    reg int x, y, l, r, flag, xodd, xeven, yodd, yeven, drop;
    for (; m--; ) {
        x = read(); y = read(); l = read(); r = read();
        xodd = xeven = yodd = yeven = n + 1;
        for (reg int i = l; i <= r; ++i) {
            if (i & 1) {
                if (a[i] == x)
                    xodd = i;
                if (a[i] == y)
                    yodd = i;
            } else {
                if (a[i] == x)
                    xeven = i;
                if (a[i] == y)
                    yeven = i;
            }
        }
        flag = 0; drop = 0;
        for (; l <= r; ++l) {
            if (l & 1) {
                if (x == a[l] || x == drop) {
                    flag = 1;
                    putchar('A');
                    break;
                }
                if (x == y) {
                    // drop a[l]
                    drop = a[l];
                } else if (a[l] == y) {
                    // drop x
                    drop = x;
                    x = a[l];
                    xodd = nxtOdd[l];
                    xeven = nxtEven[l];
                } else if (xodd > r && nxtOdd[l] > r) {
                    if (xeven > nxtEven[l]) {
                        // drop a[l]
                        drop = a[l];
                    } else {
                        // drop x
                        drop = x;
                        x = a[l];
                        xodd = nxtOdd[l];
                        xeven = nxtEven[l];
                    }
                } else if (xodd > r && nxtOdd[l] <= r) {
                    // drop x
                    drop = x;
                    x = a[l];
                    xodd = nxtOdd[l];
                    xeven = nxtEven[l];
                } else if (xodd <= r && nxtOdd[l] > r) {
                    // drop a[l]
                    drop = a[l];
                } else if (xodd <= r && nxtOdd[l] <= r) {
                    if (xodd < nxtOdd[l]) {
                        // drop a[l]
                        drop = a[l];
                    } else {
                        // drop x
                        drop = x;
                        x = a[l];
                        xodd = nxtOdd[l];
                        xeven = nxtEven[l];
                    }
                }
            } else {
                if (y == a[l] || y == drop) {
                    flag = 1;
                    putchar('B');
                    break;
                }
                if (y == x) {
                    // drop a[l]
                    drop = a[l];
                } else if (a[l] == x) {
                    // drop y
                    drop = y;
                    y = a[l];
                    yodd = nxtOdd[l];
                    yeven = nxtEven[l];
                } else if (yeven > r && nxtEven[l] > r) {
                    if (yodd > nxtOdd[l]) {
                        // drop a[l]
                        drop = a[l];
                    } else {
                        // drop y
                        drop = y;
                        y = a[l];
                        yodd = nxtOdd[l];
                        yeven = nxtEven[l];
                    }
                } else if (yeven > r && nxtEven[l] <= r) {
                    // drop y
                    drop = y;
                    y = a[l];
                    yodd = nxtOdd[l];
                    yeven = nxtEven[l];
                } else if (yeven <= r && nxtEven[l] > r) {
                    // drop a[l]
                    drop = a[l];
                } else if (yeven <= r && nxtEven[l] <= r) {
                    if (yeven < nxtEven[l]) {
                        // drop a[l]
                        drop = a[l];
                    } else {
                        // drop y
                        drop = y;
                        y = a[l];
                        yodd = nxtOdd[l];
                        yeven = nxtEven[l];
                    }
                }
            }
            // printf("%d: %d %d\n", l, x, y);
        }
        if (!flag)
            putchar('D');
        putchar('\n');
    }
// #ifndef ONLINE_JUDGE
//     while (1);
// #endif
    return 0;
}