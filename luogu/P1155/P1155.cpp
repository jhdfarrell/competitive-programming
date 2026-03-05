#include <cstdio>
#define reg register

constexpr int maxn = 1010;
constexpr int maxm = 1000010;
constexpr int mlg = 11;

struct Node {
    int u, v;
    Node *next;
};

char out[maxn << 1];
int a[maxn], s1[maxn], s2[maxn];
int num[maxn << 1];

inline int min(int aa, int bb) {
    return aa < bb ? aa : bb;
}
inline int read() {
    reg int rtn = 0;
    reg char c;
    for (c = getchar(); c < '0' || c > '9'; c = getchar());
    for (; c >= '0' && c <= '9'; c = getchar())
        rtn = (rtn << 3) + (rtn << 1) + c - 48;
    return rtn;
}

int col[maxn];
Node *head[maxn];
Node sheet[maxm << 1];
inline void add(int u, int v, int *cnt) {
    sheet[++*cnt].u = u;
    sheet[*cnt].v = v;
    sheet[*cnt].next = head[u];
    head[u] = &sheet[*cnt];
}

int que[maxn];
int bfs(int st) {
    reg int l = 1, r = 0, tmp, d;
    que[++r] = st;
    for (; l <= r; ) {
        tmp = que[l++];
        for (reg Node *i = head[tmp]; i != nullptr; i = i->next) {
            d = i->v;
            if (col[d]) {
                if (col[d] == col[tmp])
                    return 1;
                if (col[d] != col[tmp])
                    continue;
            }
            col[d] = col[tmp] ^ 3;
            que[++r] = d;
        }
    }
    return 0;
}

int main() {
    reg int n, cnt;
    
    n = read();
    for (reg int i = 1; i <= n; ++i)
        a[i] = read();
    
    reg int mx = 0x7fffffff;
    for (reg int i = n; i; --i) {
        mx = min(mx, a[i]);
        for (reg int j = i - 1; j; --j) {
            if (mx < a[j] && a[j] < a[i]) {
                add(i, j, &cnt); add(j, i, &cnt);
            }
        }
    }
    
    for (reg int i = 1; i <= n; ++i) {
        if (!col[i]) {
            col[i] = 1;
            if (bfs(i)) {
                putchar('0');
                return 0;
            }
        }
    }

    reg int ct = 0;
    for (reg int i = 1, pos = 1, n1 = 0, n2 = 0; pos <= n; ) {
        if (n1 && s1[n1] == pos) {
            if (out[ct] == 'b')
                ++num[ct];
            else out[++ct] = 'b', num[ct] = 1;
            --n1; ++pos;
        } else if (n2 && s2[n2] == pos) {
            if (out[ct] == 'd')
                ++num[ct];
            else out[++ct] = 'd', num[ct] = 1;
            --n2; ++pos;
        } else if (col[i] & 1) {
            if (out[ct] == 'a')
                ++num[ct];
            else out[++ct] = 'a', num[ct] = 1;
            s1[++n1] = a[i++];
        } else {
            if (out[ct] == 'c')
                ++num[ct];
            else out[++ct] = 'c', num[ct] = 1;
            s2[++n2] = a[i++];
        }
    }
    
    for (reg int i = 1; i <= ct; ++i) {
        if (out[i] == 'd' && out[i + 1] == 'a') {
            for (; num[i + 1]--; ) {
                putchar('a');
                putchar(' ');
            }
            for (; num[i]--; ) {
                putchar('d');
                putchar(' ');
            }
            ++i;
        } else {
            for (; num[i]--; ) {
                putchar(out[i]);
                putchar(' ');
            }
        }
    }

#ifndef ONLINE_JUDGE
    while (1);
#endif

    return 0;
}