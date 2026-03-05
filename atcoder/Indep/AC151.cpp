#include <cstdio>
#define reg register

constexpr int maxn = 5000010;

char sto[maxn];
int stv[maxn], prior[256];

inline int pow(int a, int n) {
    reg int rtn = 1;
    for (; n; ) {
        if (n & 1)
            rtn *= a;
        a *= a;
        n >>= 1;
    }
    return rtn;
}

inline int op(char op, int a, int b) {
    switch (op) {
    case '+':
        return a + b;
    case '-':
        return a - b;
    case '*':
        return a * b;
    case '/':
        return a / b;
    case '^':
        return pow(a, b);
    }
}
inline int min(int aa, int bb) {
    return aa < bb ? aa : bb;
}

int main() {
    prior['^'] = 0;
    prior['*'] = prior['/'] = 1;
    prior['+'] = prior['-'] = 2;
    prior['('] = 3;

    reg int top = 0, tov = 0, flg, tmp;
    reg char c, turn = 'n';
    for (c = getchar(); c != EOF && c != '\n'; ) {
        if (c >= '0' && c <= '9' || c == '-' && turn == 'n') {
            turn = 'o';
            if (c == '-')
                flg = 1, tmp = 0;
            else flg = 0, tmp = c - 48;
            for (; c = getchar(), c >= '0' && c <= '9' && c != EOF && c != '\n'; )
                tmp = tmp * 10 + c - 48;
            if (flg) stv[++tov] = min(-tmp, -1);
            else stv[++tov] = tmp;
            if (c == '(')
                sto[++top] = '*';
        } else {
            turn = 'n';
            if (c == '(') {
                sto[++top] = '(';
            } else if (c == ')') {
                turn = 'o';
                for (; top && tov >= 2 && sto[top] != '('; --tov)
                    stv[tov - 1] = op(sto[top--], stv[tov - 1], stv[tov]);
                --top;
            } else {
                if (top && prior[sto[top]] <= prior[c]) {
                    stv[tov - 1] = op(sto[top--], stv[tov - 1], stv[tov]);
                    --tov;
                }
                sto[++top] = c;
            }
            c = getchar();
        }
        // for (reg int i = 1; i <= top; ++i)printf("%c ", sto[i]);
        // putchar('\n'); for (reg int i = 1; i <= tov; ++i)printf("%d ", stv[i]);
        // putchar('\n');
    }
    for (; top && tov >= 2; ) {
        if (sto[top] == '(') {
            --top;
            continue;
        }
        stv[tov - 1] = op(sto[top--], stv[tov - 1], stv[tov]);
        --tov;
    }
    printf("%d", stv[1]);
    
#ifndef ONLINE_JUDGE
    while (1);
#endif

    return 0;
}