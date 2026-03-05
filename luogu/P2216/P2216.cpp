#include <cstdio>
#include <cstdlib>
#include <algorithm>
using namespace std;

const int maxn = 1007;

struct Queue {
    int lt, rt;
    int arr[maxn];
};

int n, m, k, ans, a[maxn], min_r[maxn][maxn], max_r[maxn][maxn];
Queue qmin_r, qmax_r, qmin_m[maxn], qmax_m[maxn];

inline int read() {
    char c;
    int rtn = 0;
    do c = getchar();
    while (c < '0' || c>'9');
    do rtn = rtn * 10 + c - '0', c = getchar();
    while (c >= '0' && c <= '9');
    return rtn;
}

int main() {
    n = read(), m = read(), k = read();

    for (int j = 1; j <= m;j++)
        qmin_m[j].lt = qmax_m[j].lt = 1, qmin_m[j].rt = qmax_m[j].rt = 0;

    ans = 0x7fffffff;
    for (int i = 1; i <= n; i++) {
        qmin_r.lt = qmax_r.lt = 1, qmin_r.rt = qmax_r.rt = 0;
        for (int j = 1; j <= m; j++) {
            a[j] = read();

            while (qmin_r.lt <= qmin_r.rt && qmin_r.arr[qmin_r.lt] <= j-k)
                qmin_r.lt++;
            while (qmin_r.lt <= qmin_r.rt && a[qmin_r.arr[qmin_r.rt]] >= a[j])
                qmin_r.rt--;
            qmin_r.arr[++qmin_r.rt] = j;

            while (qmax_r.lt <= qmax_r.rt && qmax_r.arr[qmax_r.lt] <= j-k)
                qmax_r.lt++;
            while (qmax_r.lt <= qmax_r.rt && a[qmax_r.arr[qmax_r.rt]] <= a[j])
                qmax_r.rt--;
            qmax_r.arr[++qmax_r.rt] = j;

            // note that min_r[j] points the section which END at j, NOT START at j
            if (j >= k) {
                min_r[i][j] = a[qmin_r.arr[qmin_r.lt]];
                max_r[i][j] = a[qmax_r.arr[qmax_r.lt]];
                
                while (qmin_m[j].lt <= qmin_m[j].rt && qmin_m[j].arr[qmin_m[j].lt] <= i - k)
                    qmin_m[j].lt++;
                while (qmin_m[j].lt <= qmin_m[j].rt && min_r[qmin_m[j].arr[qmin_m[j].rt]][j] >= min_r[i][j])
                    qmin_m[j].rt--;
                qmin_m[j].arr[++qmin_m[j].rt] = i;

                while (qmax_m[j].lt <= qmax_m[j].rt && qmax_m[j].arr[qmax_m[j].lt] <= i - k)
                    qmax_m[j].lt++;
                while (qmax_m[j].lt <= qmax_m[j].rt && max_r[qmax_m[j].arr[qmax_m[j].rt]][j] <= max_r[i][j])
                    qmax_m[j].rt--;
                qmax_m[j].arr[++qmax_m[j].rt] = i;

                if (i >= k)
                    ans = min(ans, max_r[qmax_m[j].arr[qmax_m[j].lt]][j] - min_r[qmin_m[j].arr[qmin_m[j].lt]][j]);
            }
        }
    }

    printf("%d", ans);
    
#ifndef ONLINE_JUDGE
    system("PAUSE");
#endif

    return 0;
}