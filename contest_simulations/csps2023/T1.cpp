#include <cstdio>
// #include <iostream>
using namespace std;

#define TEST

typedef long long ll;

void read(int &rtn) {
    char c = getchar();
    bool rev = false;
    rtn = 0;
    while (c < '0' || c > '9')
        rev |= (c == '-'), c = getchar();
    while (c >= '0' && c <= '9')
        rtn = (rtn << 3) + (rtn << 1) + c - 48, c = getchar();
    if (rev) rtn = -rtn;
}
void read(ll &rtn) {
    char c = getchar();
    bool rev = false;
    rtn = 0LL;
    while (c < '0' || c > '9')
        rev |= (c == '-'), c = getchar();
    while (c >= '0' && c <= '9')
        rtn = (rtn << 3) + (rtn << 1) + c - 48, c = getchar();
    if (rev) rtn = -rtn;
}

const int maxn = 8;

int states[maxn][5], lock[5];

int myMod(int a, int b) { return a >= b ? a - b : a < 0 ? a + b : a; }
bool obtain(int fst, int scd, int state_ind) {
    const int diff1 = myMod(states[state_ind][fst] - lock[fst], 10);
    const int diff2 = myMod(states[state_ind][scd] - lock[scd], 10);
    if (diff1 != diff2 || !diff1) return false;
    if (fst != 0 && scd != 0 && lock[0] != states[state_ind][0]) return false;
    if (fst != 1 && scd != 1 && lock[1] != states[state_ind][1]) return false;
    if (fst != 2 && scd != 2 && lock[2] != states[state_ind][2]) return false;
    if (fst != 3 && scd != 3 && lock[3] != states[state_ind][3]) return false;
    if (fst != 4 && scd != 4 && lock[4] != states[state_ind][4]) return false;
    return true;
}

int main() {
    // #ifdef TEST
    // ios::sync_with_stdio(0);
    // cin.tie(0); cout.tie(0);
    // #else
    // ios::sync_with_stdio(1);
    // #endif
    // freopen("./lock/lock1.in", "r", stdin);

    int n; read(n);
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < 5; ++j)
            read(states[i][j]);
    int tot = 0;
    for (lock[0] = 0; lock[0] <= 9; ++lock[0]) {
        for (lock[1] = 0; lock[1] <= 9; ++lock[1]) {
            for (lock[2] = 0; lock[2] <= 9; ++lock[2]) {
                for (lock[3] = 0; lock[3] <= 9; ++lock[3]) {
                    for (lock[4] = 0; lock[4] <= 9; ++lock[4]) {
                        bool ans = true;
                        for (int j = 0; j < n; ++j) {
                            bool ans_j = false;
                            for (int k = 0; k < 5; ++k)
                                if (obtain(k, k, j))
                                    ans_j = true;
                            if (ans_j) continue;
                            for (int k = 0; k < 4; ++k)
                                if (obtain(k, k + 1, j))
                                    ans_j = true;
                            if (ans_j) continue;
                            ans = false;
                            break;
                        }
                        if (ans)
                            // printf("%d %d %d %d %d\n", lock[0], lock[1], lock[2], lock[3], lock[4]),
                            ++tot;
                    }
                }
            }
        }
    }
    printf("%d", tot);

    #ifndef TEST
    while (1);
    #endif
    return 0;
}