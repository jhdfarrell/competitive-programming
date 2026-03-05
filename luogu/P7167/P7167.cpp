#include <cstdio>
#include <algorithm>
#include <stack>
using namespace std;

typedef long long LL;

const int maxn = 100007;
const int maxm = maxn << 1;
const int mlg = 20;

struct Plat {
    int d, c;
};

int n, m, fa[maxn][mlg], val[maxn][mlg];
Plat plats[maxn];

inline void monoStack() {
    stack<int> stk;
    for (int i = 1; i <= n; i++) {
        while (!stk.empty() && plats[i].d > plats[stk.top()].d) {
            fa[stk.top()][0] = i;
            val[stk.top()][0] = plats[i].c;
            stk.pop();
        }
        stk.push(i);
    }
    while (!stk.empty()) {
        fa[stk.top()][0] = n + 1;
        val[stk.top()][0] = 0;
        stk.pop();
    }
}

inline void initSt() {
    fa[n + 1][0] = n + 1;
    for (int k = 1; k < mlg; k++)
        for (int i = 1; i <= n + 1; i++)
            fa[i][k] = fa[fa[i][k - 1]][k - 1],
            val[i][k] = val[i][k - 1] + val[fa[i][k-1]][k - 1];
}

inline int query(int i, int v) {
    int rtn = plats[i].c;
    for (int lg = mlg - 1; lg >= 0; lg--) {
        if (rtn + val[i][lg] < v)
            rtn += val[i][lg],
            i = fa[i][lg];
    }
    return fa[i][0];
}

int main() {
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; i++)
        scanf("%d%d", &plats[i].d, &plats[i].c);
    monoStack();

    initSt();

    int r, v;
    while (m--) {
        scanf("%d%d", &r, &v);
        if (v <= plats[r].c) {
            printf("%d\n", r);
            continue;
        }
        printf("%d\n", query(r, v) % (n + 1));
    }

#ifndef ONLINE_JUDGE
    system("PAUSE");
#endif

    return 0;
}