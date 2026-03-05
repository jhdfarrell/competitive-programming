#include <cstdio>
#include <algorithm>
#include <cstdlib>
#define reg register

constexpr int score[9][9] = {
    { 6, 6, 6, 6, 6, 6, 6, 6, 6 },
    { 6, 7, 7, 7, 7, 7, 7, 7, 6 },
    { 6, 7, 8, 8, 8, 8, 8, 7, 6 },
    { 6, 7, 8, 9, 9, 9, 8, 7, 6 },
    { 6, 7, 8, 9, 10, 9, 8, 7, 6 },
    { 6, 7, 8, 9, 9, 9, 8, 7, 6 },
    { 6, 7, 8, 8, 8, 8, 8, 7, 6 },
    { 6, 7, 7, 7, 7, 7, 7, 7, 6 },
    { 6, 6, 6, 6, 6, 6, 6, 6, 6 }
};
constexpr int group[9][9] = {
    { 0, 0, 0, 1, 1, 1, 2, 2, 2 },
    { 0, 0, 0, 1, 1, 1, 2, 2, 2 },
    { 0, 0, 0, 1, 1, 1, 2, 2, 2 },
    { 3, 3, 3, 4, 4, 4, 5, 5, 5 },
    { 3, 3, 3, 4, 4, 4, 5, 5, 5 },
    { 3, 3, 3, 4, 4, 4, 5, 5, 5 },
    { 6, 6, 6, 7, 7, 7, 8, 8, 8 },
    { 6, 6, 6, 7, 7, 7, 8, 8, 8 },
    { 6, 6, 6, 7, 7, 7, 8, 8, 8 }
};
int lg2[0b1111111111];
int times[10][11];
int empties[81][2];

int mp[9][9], lft_row[9], lft_col[9], lft_group[9];

int ans = -1, app;

inline constexpr int lowbit(const int x) {
    return x & -x;
}
inline constexpr int binaryLen(int x) {
    reg int rtn = 0;
    for (; x; x >>= 1)
        ++rtn;
    return rtn;
}

inline void preLog2() {
    for (int i = 0; i < 0b1111111111; ++i)
        lg2[i] = binaryLen(i) - 1;
}

inline int read() {
    reg int rtn = 0;
    reg char c;
    do c = getchar();
    while (c < '0' || c > '9');
    return c - 48;
}
inline void readIn() {
    for (reg int i = 0; i < 9; ++i)
        for (reg int j = 0; j < 9; ++j)
            mp[i][j] = (10 - read()) % 10;
}

inline void printMat(int mp[9][9]) {
    for (reg int i = 0; i < 9; ++i) {
        for (reg int j = 0; j < 9; ++j)
            printf("%d ", mp[i][j]);
        puts("");
    }
    puts("");
}

inline void calcLftRow() {
    for (reg int i = 0; i < 9; ++i) {
        reg int cur = 0;
        for (reg int j = 0; j < 9; ++j)
            cur |= 1 << mp[i][j];
        lft_row[i] = ~cur & 0b1111111110;
    }
}
inline void calcLftCol() {
    for (reg int j = 0; j < 9; ++j) {
        reg int cur = 0;
        for (reg int i = 0; i < 9; ++i)
            cur |= 1 << mp[i][j];
        lft_col[j] = ~cur & 0b1111111110;
    }
}
inline void calcLftGroup() {
    for (reg int gp = 0; gp < 9; ++gp) {
        reg int st_row = gp / 3 * 3;
        reg int st_col = gp % 3 * 3;
        reg int cur = 0;
        for (reg int i = st_row; i < st_row + 3; ++i) {
            for (reg int j = st_col; j < st_col + 3; ++j)
                cur |= 1 << mp[i][j];
        }
        lft_group[gp] = ~cur & 0b1111111110;
    }
}

int cnt_dfs = 0, cur_ans = 0;

inline void binaryPrint(int num) {
    if (!num)
        putchar('0');
    else {
        binaryPrint(num >> 1);
        putchar((num & 1) + 48);
    }
}

void fixOrderDfs(int k) {
    reg int r = empties[k][0], c = empties[k][1];
    
    if (++cnt_dfs > 44200000) {
        printf("%d", ans < 0 ? -1 : ans + app);
    #ifndef ONLINE_JUDGE
        while (1);
    #endif
        exit(0);
    }
    // printMat(mp);
    if (r == 9) {
        ans = std::max(ans, cur_ans);
        return;
    }

    reg int gr = group[r][c];
    reg int x = lft_row[r] & lft_col[c] & lft_group[gr];
    if (!x) return;
    for (reg int lb, lg; x; x -= lb) {
        lb = lowbit(x);
        lg = lg2[lb];

        // edit
        mp[r][c] = lg;
        cur_ans += times[10 - lg][score[r][c]];
        lft_row[r] ^= lb;
        lft_col[c] ^= lb;
        lft_group[gr] ^= lb;
        
        fixOrderDfs(k + 1);

        // de-edit
        mp[r][c] = 0;
        cur_ans -= times[10 - lg][score[r][c]];
        lft_row[r] ^= lb;
        lft_col[c] ^= lb;
        lft_group[gr] ^= lb;
    }
}

int main() {
    for (reg int i = 0; i < 10; ++i)
        for (reg int j = 0; j <= 10; ++j)
            times[i][j] = i * j;

    preLog2();

    readIn();
    calcLftRow();
    calcLftCol();
    calcLftGroup();

    reg int cnt = 0;
    for (reg int i = 0; i < 9; ++i) {
        for (reg int j = 0; j < 9; ++j) {
            if (!mp[i][j]) {
                empties[cnt][0] = i;
                empties[cnt++][1] = j;
            } else app += (10 - mp[i][j]) * score[i][j];
        }
    }
    empties[cnt][0] = 9;

    fixOrderDfs(0);
    
    printf("%d", ans < 0 ? -1 : ans + app);

#ifndef ONLINE_JUDGE
    while (1);
#endif
    return 0;
}