#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <random>
#define reg register
#ifndef ONLINE_JUDGE
// #define DEBUG
#endif

constexpr int full = 0b11111111111111111111111111;

char ord[26] = { 'A', 'B', 'C', 'D', 'E' };

bool vis[26];
int n;
int num[100], lft[100];
char A[26], B[26], C[26];
// (a,b):   a rel[a][b][0] b                = rel[a][b][1]
// or:      a rel[a][b][0] b rel[a][b][0] 1 = rel[a][b][1]
char rel[100][100][2];

inline constexpr int mod10(const int x, const int n) {
    return x >= n ? x - n : (x < 0 ? x + n : x);
}
inline constexpr int lowbit(const int x) {
    return x & -x;
}
inline int popcount(int x) {
    reg int rtn = 0;
    for (; x; x -= lowbit(x))
        ++rtn;
    return rtn;
}
inline int lg2(int x) {
    reg int rtn = 0;
    for (; x; x >>= 1)
        ++rtn;
    return rtn - 1;
}
bool checkValid() {
    reg int m;
    for (reg int i = n - 1; ~i; --i) {
        if (~num[A[i]] && ~num[B[i]] && ~num[C[i]]) {
            m = num[A[i]] + num[B[i]];
            if (i == n - 1) {
                if (mod10(m, n) != num[C[i]])
                    return false;
            } else if (!i) {
                if (m != num[C[i]] && m + 1 != num[C[i]])
                    return false;
            } else {
                if (mod10(m, n) != num[C[i]] && mod10(m + 1, n) != num[C[i]])
                    return false;
            }
        }
    }
    return true;
}
bool checkValidSol() {
    reg int fr = 0;
    for (reg int i = n - 1, m; ~i; --i) {
        m = num[A[i]] + num[B[i]] + fr;
        if (mod10(m, n) != num[C[i]])
            return false;
        fr = (m >= n);
    }
    return true;
}
void output() {
    for (int i = 0; i < n; ++i)
        printf("%d ", num[i + 'A']);
    puts("");
}

void binaryPrint(int m) {
    if (!m)putchar('0');
    else {
        binaryPrint(m >> 1);
        putchar((m & 1) + 48);
    }
}

void dfs(int layer) {
#ifdef DEBUG
    for (int i = 0; i < n; ++i) {
        printf("%d ", num['A' + i]);
    }
    puts("");
    for (int i = 0; i < n; ++i) {
        binaryPrint(lft[i + 'A']);
        putchar(' ');
    }
    puts("");
#endif
    if (!checkValid())
        return;
    if (layer == n) {
    #ifdef DEBUG
        output();
    #endif
        if (checkValidSol()) {
            output();
        #ifndef ONLINE_JUDGE
            return;
            while (1);
        #endif
            exit(0);
        } else return;
    }

    char min_let = ord[layer];
    int cnt = !popcount(lft[min_let]) || ~num['A'];
    for (reg int i = 1, pp; i < n; ++i) {
        pp = popcount(lft[i + 'A']);
        if (!pp || ~num[i + 'A'])
            ++cnt;
    }
    if (cnt > layer) {
    #ifdef DEBUG
        printf("out:%d %d\n", cnt, layer);
    #endif
        return;
    }
#ifdef DEBUG
    printf("%c %d\n", min_let, min_val);
#endif
    int cpy[26];
    for (reg int i = 'A'; i < 'A' + n; ++i)
        cpy[i - 'A'] = lft[i];
    for (reg int x = lft[min_let]; x; x -= lowbit(x)) {
        reg int lg = lg2(lowbit(x));
        if (vis[lg])
            continue;
        for (reg int i = 0; i < n; ++i) {
            reg char a = min_let, b = i + 'A', c = rel[a][b][1], op = rel[a][b][0];
            if (a == c)
                continue;
            if (!~num[b])
                continue;
            // if (op == '+')
            //     lft[c] &= 1 << mod10(lg + num[b], n) | 1 << mod10(lg + num[b] + 1, n);
            // else lft[c] &= 1 << mod10(lg - num[b], n) | 1 << mod10(lg - num[b] - 1, n);
        }
        num[min_let] = lg;
        vis[lg] = 1;
        dfs(layer + 1);
        for (reg int i = 'A'; i < 'A' + n; ++i)
            lft[i] = cpy[i - 'A'];
        vis[lg] = 0;
    }
    num[min_let] = -1;
}

int main() {
    scanf("%d", &n);
    scanf("%s%s%s", A, B, C);

    for (reg int i = 0; i < n; ++i) {
        lft[i + 'A'] = (1 << n) - 1; num[i + 'A'] = -1;
        // a + b = c & b + a = c
        rel[A[i]][B[i]][0] = '+', rel[A[i]][B[i]][1] = C[i];
        rel[B[i]][A[i]][0] = '+', rel[B[i]][A[i]][1] = C[i];
        // c - a = b & c - b = a
        rel[C[i]][A[i]][0] = '-', rel[C[i]][A[i]][1] = B[i];
        rel[C[i]][B[i]][0] = '-', rel[C[i]][B[i]][1] = A[i];
    }

    for (reg int i = n - 1, cnt = 0; ~i; --i) {
        if (!vis[A[i] - 'A']) {
            vis[A[i] - 'A'] = 1;
            ord[cnt++] = A[i];
        }
        if (!vis[B[i] - 'A']) {
            vis[B[i] - 'A'] = 1;
            ord[cnt++] = B[i];
        }
        if (!vis[C[i] - 'A']) {
            vis[C[i] - 'A'] = 1;
            ord[cnt++] = C[i];
        }
    }
    memset(vis, 0, sizeof(vis));

    dfs(0);

#ifndef ONLINE_JUDGE
    while (1);
#endif
    return 0;
}