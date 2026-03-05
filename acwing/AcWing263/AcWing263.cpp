#include <iostream>
#include <cmath>
#include <vector>
#include <algorithm>

// #ifndef ONLINE_JUDGE
// #define ONLINE_JUDGE
// #endif

#ifdef ONLINE_JUDGE
#define TEST
#endif
#ifndef TEST
#define DEBUG
#endif

typedef long long ll;

using namespace std;

#ifdef DEBUG
constexpr bool debug = true;
#else
constexpr bool debug = false;
#endif

constexpr int maxn = 100010, maxsqrtn = 320;
constexpr int eval(const int x) { return !x ? 0 : !(x & 1); }

int n, c, m, block_size, block_num, C[maxn];
int app_by_block[maxn][maxsqrtn];
int cnt[maxn], cnt_even[maxsqrtn][maxsqrtn];

void input() {
    cin >> n >> c >> m;
    for (int i = 1; i <= n; ++i)
        cin >> C[i];
}

void preprocess() {
    block_size = max((int)sqrt(n), 2), block_num = (n + block_size - 1) / block_size;

    for (int i = 1; i <= block_num; ++i) {
        int cur = (i - 1) * block_size + 1, tmp = 0;
        cnt_even[i][i - 1] = 0;
        for (int j = i; j <= block_num; ++j) {
            for (; cur <= min(block_size * j, n); ++cur)
                tmp += eval(cnt[C[cur]] + 1) - eval(cnt[C[cur]]), ++cnt[C[cur]];
            cnt_even[i][j] = tmp;
        }
        for (int j = 1; j <= c; ++j)
            cnt[j] = 0;
    }

    for (int i = 1, cur = 1; i <= block_num; ++i) {
        while (cur <= block_size * i && cur <= n)
            ++cnt[C[cur++]];
        for (int j = 1; j <= c; ++j)
            app_by_block[j][i] = cnt[j];
    }
    
    for (int j = 1; j <= c; ++j)
        cnt[j] = 0;
}

int simulate(const int l, const int r) {
    int rtn = 0;
    for (int i = l; i <= r; ++i)
        ++cnt[C[i]];
    for (int i = l; i <= r; ++i)
        rtn += eval(cnt[C[i]]), cnt[C[i]] = 0;
    return rtn;
}
int diff(const int lrest_st, const int lrest_ed, const int rrest_st, const int rrest_ed, const int lblock, const int rblock) {
    int rtn = 0;
    for (int i = lrest_st; i <= lrest_ed; ++i) {
        ++cnt[C[i]];
        rtn += eval(cnt[C[i]] + app_by_block[C[i]][rblock] - app_by_block[C[i]][lblock - 1])
            - eval(cnt[C[i]] + app_by_block[C[i]][rblock] - app_by_block[C[i]][lblock - 1] - 1);
    }
    for (int i = rrest_st; i <= rrest_ed; ++i) {
        ++cnt[C[i]];
        rtn += eval(cnt[C[i]] + app_by_block[C[i]][rblock] - app_by_block[C[i]][lblock - 1])
            - eval(cnt[C[i]] + app_by_block[C[i]][rblock] - app_by_block[C[i]][lblock - 1] - 1);
    }
    for (int i = lrest_st; i <= lrest_ed; ++i)
        cnt[C[i]] = 0;
    for (int i = rrest_st; i <= rrest_ed; ++i)
        cnt[C[i]] = 0;
    return rtn;
}

void queries() {
    int l, r, lst = 0;
    for (int i = 1; i <= m; ++i) {
        cin >> l >> r;
        l = (l + lst) % n + 1, r = (r + lst) % n + 1;
        if (l > r) swap(l, r);
        
        const int lblock = min((l + block_size - 2) / block_size + 1, block_num + 1);
        const int rblock = (r == n ? block_num : r / block_size);
        if (rblock + 1 == lblock - 1) lst = simulate(l, r);
        else lst = cnt_even[lblock][rblock] + diff(l, min(block_size * (lblock - 1), n), min(block_size * rblock, n) + 1, r, lblock, rblock);
        cout << lst << '\n';
    }
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif
    
    // type in your program here
    input();
    preprocess();
    queries();

    #ifndef TEST
    while (true);
    #endif

    return 0;
}