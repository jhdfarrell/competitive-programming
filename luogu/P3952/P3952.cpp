#include <bits/stdc++.h>
using namespace std;

inline void toInt(const char* str, int &rtn) {
    int pt = 0;
    rtn = 0;
    while (str[pt] != '\0' && str[pt] < '0' || str[pt] > '9')
        ++pt;
    while (str[pt] >= '0' && str[pt] <= '9')
        rtn = (rtn << 3) + (rtn << 1) + str[pt++] - '0';
}

inline void inputTimeComplex(int &rtn) {
    char str[10];
    scanf("%s", str);
    assert(str[0] == 'O');
    if (str[2] == '1')
        rtn = 0;
    else toInt(str + 2, rtn);
}

inline void input(int &rtn) {
    // 0 : n
    char c = getchar();
    rtn = 0;
    while (c == ' ' || c == '\n')
        c = getchar();
    while ((c < '0' || c > '9') && c != ' ' && c != '\n')
        c = getchar();
    while (c >= '0' && c <= '9')
        rtn = (rtn << 3) + (rtn << 1) + c - '0', c = getchar();
}

int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    #endif
    
    int T;
    input(T);
    while (T--) {
        int ln;
        input(ln);
        int timeComp;
        inputTimeComplex(timeComp);
        bool occupied[26] = { };
        int top = 0, stk[110];
        char stk_c[110];
        bool valid = true;
        int mx = 0;
        stk[0] = 0;
        while (ln--) {
            char c = getchar();
            while (c != 'F' && c != 'E')
                c = getchar();
            if (c == 'F') {
                c = getchar();
                while (c < 'a' || c > 'z')
                    c = getchar();
                if (occupied[c - 'a'])
                    valid = false;
                occupied[c - 'a'] = true;
                int l, r;
                input(l), input(r);
                if (!valid) continue;
                stk_c[++top] = c;
                if (!l && r || r && r < l) stk[top] = -0x3f3f3f3f;
                else if (l <= r) stk[top] = stk[top - 1];
                else stk[top] = stk[top - 1] + 1, mx = max(mx, stk[top]);
            } else {
                if (!top)
                    valid = false;
                if (!valid) continue;
                occupied[stk_c[top--] - 'a'] = false;
            }
        }
        valid &= !top;
        printf("%s\n", valid ? timeComp == mx ? "Yes" : "No" : "ERR");
    }

    #ifndef ONLINE_JUDGE
    while (true);
    #endif
    return 0;
}