#include <iostream>
#include <algorithm>
#include <cstdio>
using namespace std;

constexpr int maxn = 105, maxm = 10005;

int head[maxn], ver[maxm], nxt[maxm], tot;
int dfn[maxn], low[maxn], c[maxn], s[maxn];
int n, num, top, cnt;
int in[maxn], out[maxn];
bool ins[maxn];

void add(int x, int y) {
    ver[++tot] = y, nxt[tot] = head[x], head[x] = tot;
}

void tarjan(int x) {
    low[x] = dfn[x] = ++num;
    s[++top] = x; ins[x] = true;
    for (int i = head[x]; i; i = nxt[i]) {
        int y = ver[i];
        if (!dfn[y]) {
            tarjan(y);
            low[x] = min(low[x], low[y]);
        } else if (ins[y])
            low[x] = min(low[x], dfn[y]);
    }
    if (dfn[x] == low[x]) {
        ++cnt;
        int y;
        do {
            y = s[top--];
            ins[y] = false;
            c[y] = cnt;
        } while (x != y);
    }
}

int main() {
    scanf("%d", &n);
    for (int i = 1; i <= n; ++i) {
        int j;
        while (scanf("%d", &j), j)
            add(i, j);
    }
    for (int i = 1; i <= n; ++i)
        if (!dfn[i]) tarjan(i);
    for (int x = 1; x <= n; ++x)
        for (int i = head[x]; i; i = nxt[i]) {
            int y = ver[i];
            if (c[x] == c[y]) continue;
            ++in[c[y]], ++out[c[x]];
        }
    int zero_in = 0, zero_out = 0;
    for (int i = 1; i <= cnt; ++i) {
        if (!in[i]) ++zero_in;
        if (!out[i]) ++zero_out;
    }
    printf("%d\n", zero_in);
    printf("%d\n", (cnt == 1 ? 0 : max(zero_in, zero_out)));
}