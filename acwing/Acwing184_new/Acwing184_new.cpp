#include <cstdio>
#include <cstdlib>
#include <cstring>
#define reg register
#ifndef ONLINE_JUDGE
// #define DEBUG
#endif

char ord[26] = { 'A', 'B', 'C', 'D', 'E' };

bool vis[26];
int n;
int num[26];
char A[26], B[26], C[26];

inline constexpr int mod10(const int x, const int n) {
    return x >= n ? x - n : (x < 0 ? x + n : x);
}

bool checkValid() {
    reg int m;
    for (reg int i = n - 1; ~i; --i) {
        if (~num[A[i] - 'A'] && ~num[B[i] - 'A'] && ~num[C[i] - 'A']) {
            m = num[A[i] - 'A'] + num[B[i] - 'A'];
            if (i == n - 1) {
                if (mod10(m, n) != num[C[i] - 'A'])
                    return false;
            } else if (!i) {
                if (m != num[C[i] - 'A'] && m + 1 != num[C[i] - 'A'])
                    return false;
            } else {
                if (mod10(m, n) != num[C[i] - 'A'] && mod10(m + 1, n) != num[C[i] - 'A'])
                    return false;
            }
        }
    }
    return true;
}
bool checkValidSol() {
    reg int fr = 0;
    for (reg int i = n - 1, m; ~i; --i) {
        m = num[A[i] - 'A'] + num[B[i] - 'A'] + fr;
        if (mod10(m, n) != num[C[i] - 'A'])
            return false;
        fr = (m >= n);
    }
    return true;
}
void output() {
    for (int i = 0; i < n; ++i)
        printf("%d ", num[i]);
    puts("");
}

void dfs(int layer) {
#ifdef DEBUG
    for (int i = 0; i < n; ++i) {
        printf("%d ", num[i]);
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
    
    for (reg int lg = n - 1; ~lg; --lg) {
        if (vis[lg])
            continue;
        num[ord[layer] - 'A'] = lg;
        vis[lg] = 1;
        dfs(layer + 1);
        vis[lg] = 0;
    }
    num[ord[layer] - 'A'] = -1;
}

int main() {
    scanf("%d", &n);
    scanf("%s%s%s", A, B, C);

    for (reg int i = 0; i < n; ++i) {
        num[i] = -1;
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
    for (int i = 0; i < 26; ++i)
        vis[i] = 0;

    dfs(0);

#ifndef ONLINE_JUDGE
    while (1);
#endif
    return 0;
}