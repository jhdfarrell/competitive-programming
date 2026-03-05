#include <iostream>
#include <cstring>
#include <cstdio>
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

constexpr int pow3[] = { 1,3,9,27,81,243,729,2187,6561,19683,59049 };

constexpr int maxn = 101, maxm = 11, maxs = pow3[10];

int N, M, S, n_valid[maxn];
int valid_states[maxn][maxs];
bool occup[maxn][maxm], valid[maxn][maxs];

void input() {
    char c;
    cin >> N >> M;
    S = pow3[M];
    for (int i = 1; i <= N; ++i) {
        for (int j = 0; j < M; ++j) {
            do cin >> c;
            while (c != 'H' && c != 'P');
            occup[i][j] = (c == 'H');
        }
    }
}

void preprocess() {
    valid[0][0] = true;
    valid_states[0][++n_valid[0]] = 0;
    for (int r = 1; r <= N; ++r) {
        for (int state = 0; state < S; ++state) {
            const int copy = state;
            valid[r][state] = true;
            for (int i = 0, lst1 = -3, lst2 = -3; i < M; ++i) {
                const int state_i = state % 3;
                if (state_i == 1) {
                    if (i - lst1 < 3 || occup[r - 1][i] || r == 1) {
                        valid[r][copy] = false;
                        break;
                    }
                    lst1 = i;
                } else if (state_i == 2) {
                    if (i - lst2 < 3 || occup[r][i]) {
                        valid[r][copy] = false;
                        break;
                    }
                    lst2 = i;
                }
                state /= 3;
            }
            if (valid[r][copy])
                valid_states[r][++n_valid[r]] = copy;
            state = copy;
        }
    }
}

int stand[maxm], dp[2][maxs];

void calcNextLine(const int row, int state) {
    for (int i = 0; i < M; ++i) {
        const int bit = state % 3;
        if (bit == 0) {
            if (occup[row + 1][i])
                stand[M - i - 1] = 0;
            else stand[M - i - 1] = 2;
        } else stand[M - i - 1] = bit - 1;
        state /= 3;
    }
}

void dfs(const int ind, const int cur, const int cnt, const int state) {
    if (ind == M) {
        dp[1][cur] = max(dp[0][state] + cnt, dp[1][cur]);
        return;
    }
    // if (stand[ind] == 2 && (stand[ind + 1] == 2 || stand[ind + 2] == 2))
    //     dfs(ind + 1, cur * 3, cnt, state, stand);
    if (stand[ind] == 2 && cur % 3 != 2 && cur / 3 % 3 != 2)
        dfs(ind + 1, cur * 3 + stand[ind], cnt + 1, state);
    if (stand[ind] == 2)
        dfs(ind + 1, cur * 3, cnt, state);
    if (stand[ind] != 2)
        dfs(ind + 1, cur * 3 + stand[ind], cnt, state);
}

void dynamicProgram() {
    memset(dp, -1, sizeof(dp));
    dp[0][0] = 0;
    for (int r = 0; r < N; ++r) {
        memset(dp[1], -1, sizeof(dp[1]));
        for (int i_s = 1; i_s <= n_valid[r]; ++i_s) {
            const int state = valid_states[r][i_s];
            calcNextLine(r, state);
            dfs(0, 0, 0, state);
        }
        int mx = 0;
        for (int state = 0; state < S; ++state)
            mx = max(dp[1][state], mx);
        memcpy(dp[0], dp[1], sizeof(dp[0]));
    }
}

void output() {
    int ans = 0;
    for (int state = 0; state < S; ++state)
        ans = max(dp[0][state], ans);
    cout << ans;
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    input();
    preprocess();
    dynamicProgram();
    output();

    #ifndef TEST
    while (true);
    #endif

    return 0;
}