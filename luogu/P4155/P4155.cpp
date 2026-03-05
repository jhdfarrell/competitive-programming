#include <cstdio>
#include <algorithm>
#include <cmath>

using namespace std;

const int maxn = 200007, mlg = 20;

int n, m, a[maxn << 1], b[maxn << 1], bti[maxn << 3], v[maxn << 1], ans[maxn];
int st_max[maxn << 3][mlg], st_go[maxn << 1][mlg];

void init_st_max() {
    for (int k = 1; k < mlg; k++)
        for (int i = 1; i + (1 << k) - 1 <= (m << 1); i++)
            st_max[i][k] = max(st_max[i][k - 1], st_max[i + (1 << (k - 1))][k - 1]);
}

inline int query_max(int a, int b) {
    int lg = log2(b - a + 1);
    return max(st_max[a][lg], st_max[b - (1 << lg) + 1][lg]);
}

void init_st_go() {
    for (int i = 1; i <= n; i++)
        st_go[i][0] = bti[query_max(a[i], b[i])];
    for (int i = n + 1; i <= (n << 1); i++) {
        if (query_max(a[i], b[i]) <= (m << 1))
            st_go[i][0] = bti[query_max(a[i], b[i])];
        else
            st_go[i][0] = n << 1 | 1;
        // printf("%d:%d(%d), %d(%d)\n", i, query_max(a[i], b[i]), m<<1, st_go[i][0], n<<1|1);
    }
    for (int k = 0; k < mlg; k++)
        st_go[n << 1 | 1][k] = n << 1 | 1;
    for (int k = 1; k < mlg; k++)
        for (int i = 1; i <= (n << 1); i++)
            st_go[i][k] = st_go[st_go[i][k - 1]][k - 1];
}

int query_go(int i, int t) {
    for (int g = 0; g < mlg; g++)
        if (t & (1 << g))
            i = st_go[i][g];
    return i;
}

int main() {
    scanf("%d%d", &n, &m);
    
    for (int i = 1; i <= n; i++) {
        scanf("%d%d", &a[i], &b[i]);
        v[((i - 1) << 1) + 1] = a[i];
        v[((i - 1) << 1) + 2] = b[i];
    }
    sort(v + 1, v + (n << 1) + 1);
    m = unique(v + 1, v + (n << 1) + 1) - v - 1;
    for (int i = 1; i <= n; i++) {
        a[i] = lower_bound(v + 1, v + m + 1, a[i]) - v;
        b[i] = lower_bound(v + 1, v + m + 1, b[i]) - v;
        if (a[i] > b[i])
            b[i] += m;
        a[i + n] = a[i] + m;
        b[i + n] = b[i] + m;
        bti[b[i]] = i;
        bti[b[i] + m] = i + n;
        st_max[a[i]][0] = b[i];
        st_max[a[i] + m][0] = b[i] + m;
        // printf("%d\n", b[i] + m);
    }
    init_st_max();
    init_st_go();

    int mn_ans = n;
    for (int i = 1; i <= n; i++) {
        int lt = 0, rt = n, mid, ck;
        // printf("%d(%d~%d)++=%d+%d, %d\n", i, a[i], b[i], st_go[i][0], st_go[i][1], query_max(a[i], b[i]));
        while (lt <= rt) {
            mid = (lt + rt) >> 1;
            ck = query_go(i, mid);
            // printf("(%d+%d)/2=%d: %d(%d)\n", lt, rt, mid, ck, b[ck]);
            if (ck > (n << 1) || b[ck] - m >= a[i])
                rt = mid - 1;
            else
                lt = mid + 1;
        }
        ans[i] = rt + 2;
        mn_ans = min(mn_ans, ans[i]);
    }

    for (int i = 1; i <= n; i++)
        printf("%d ", min(mn_ans + 1, ans[i]));

#ifndef ONLINE_JUDGE
    system("pause");
#endif

    return 0;
}
// 5 8
// 5 1
// 6 2
// 7 3
// 8 4
// 1 5