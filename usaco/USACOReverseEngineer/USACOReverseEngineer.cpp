#include <cstdio>
#include <cstring>
#define TEST

using namespace std;
typedef long long ll;

constexpr int maxn = 110;

bool a[maxn][maxn], clear[maxn];
int b[maxn];

inline void get01(bool inp[][maxn], int ind) {
    char c;
    do c = getchar();
    while (c != '0' && c != '1');
    for (int i = 1; c == '0' || c == '1'; ++i) {
        inp[ind][i] = c - 48;
        c = getchar();
    }
}

int main() {    
    int T, n, m;

    scanf("%d", &T);
    while (T--) {
        memset(clear, 0, sizeof(clear));
        
        scanf("%d%d", &m, &n);
        for (int i = 1; i <= n; ++i) {
            get01(a, i);
            scanf("%d", &b[i]);
        }
        
        int lft = n;
        while (lft) {
            bool found_cond = false;
            for (int val = 0; val <= 1; ++val) {
                for (int i = 1; i <= m; ++i) {
                    int sm_val;
                    bool found_fst = false, conti = true;
                    for (int j = 1; j <= n; ++j) {
                        if (a[j][i] != val || clear[j])
                            continue;
                        if (!found_fst) {
                            sm_val = b[j];
                            found_fst = true;
                        } else if (b[j] != sm_val) {
                            conti = false;
                            break;
                        }
                    }
                    if (found_fst && conti) {
                        found_cond = true;
                        for (int j = 1; j <= n; ++j) {
                            if (a[j][i] != val || clear[j])
                                continue;
                            clear[j] = true, --lft;
                        }
                    }
                }
            }
            if (!found_cond)
                break;
        }
        puts(lft ? "LIE" : "OK");
    }

#ifndef TEST
    while (1);
#endif
    return 0;
}