#include <iostream>
#include <cstdio>
#include <vector>
#include <cstring>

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

constexpr int pow2[] = { 1,2,4,8,16,32,64,128,256,512,1024 };
constexpr int maxn = 150, maxm = 10, maxs = pow2[10];
constexpr int lowbit(const int x) { return x & -x; }

int N, M, S, mp[maxn][maxm], blockes[maxn];
int lg2[maxs];

short dp[2][maxs][maxs];
vector<pair<int, int>> ex[2];

void init() {
    for (int i = 0; i < 10; ++i)
        lg2[pow2[i]] = i;
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < M; ++j)
            mp[i][j] = 0;
    ex[0].clear(), ex[1].clear();
}

void getMap() {
    int cnt_broken, x, y;
    cin >> cnt_broken;
    while (cnt_broken--) {
        cin >> x >> y;
        mp[x - 1][y - 1] = true;
    }
    for (int i = 0; i < N; ++i) {
        blockes[i] = 0;
        for (int j = 0; j < M; ++j)
            if (mp[i][j])
                blockes[i] |= pow2[j];
        blockes[i] = ~blockes[i];
    }
}

#ifdef DEBUG
int cnt_tc;
#endif
void dfs(const int r, const int orig, const int lst, const int tis, const int cur, const short cnt, const int ind) {
    #ifdef DEBUG
    ++cnt_tc;
    #endif
    if (ind == M) {
        dp[1][tis][cur] = max(short(dp[0][lst][orig] + cnt), (short)dp[1][tis][cur]);
        ex[1].push_back({ tis, cur });
        return;
    }
    if (ind < M - 1
        && !(lst & pow2[ind]) && !(lst & pow2[ind + 1])
        && !(tis & pow2[ind]) && !(tis & pow2[ind + 1])
        && !mp[r - 1][ind] && !mp[r - 1][ind + 1]
        && !mp[r][ind] && !mp[r][ind + 1]
        && !mp[r + 1][ind] && !mp[r + 1][ind + 1]
        ) {
        const int nw = pow2[ind] | pow2[ind + 1];
        dfs(r, orig, lst, tis | nw, cur | nw, cnt + 1, ind + 2);
    } else if (ind < M - 2
        && !(tis & pow2[ind]) && !(tis & pow2[ind + 1]) && !(tis & pow2[ind + 2])
        && !mp[r][ind] && !mp[r][ind + 1] && !mp[r][ind + 2]
        && !mp[r + 1][ind] && !mp[r + 1][ind + 1] && !mp[r + 1][ind + 2]
        ) {
        const int nw = pow2[ind] | pow2[ind + 1] | pow2[ind + 2];
        dfs(r, orig, lst, tis | nw, cur | nw, cnt + 1, ind + 3);
    }
    dfs(r, orig, lst, tis, cur, cnt, ind + 1);
}

void dynamicProgram() {
    memset(dp, -1, sizeof(dp));
    dp[0][0][0] = 0;
    ex[0].push_back({ 0, 0 });
    for (int c = -1; c + 2 < M; ++c) {
        if (c + 3 < M) {
            if (!mp[0][c + 1] && !mp[0][c + 2] && !mp[0][c + 3] && !mp[1][c + 1] && !mp[1][c + 2] && !mp[1][c + 3]) {
                for (int s = 0; s < (pow2[c + 1]); ++s) {
                    for (int e = 0; e < (pow2[c + 1]); ++e) {
                        if (dp[0][s][e] == -1)
                            continue;
                        const int ns = s | 0b111 << c + 1;
                        if (dp[0][ns][e] == -1)
                            ex[0].push_back({ ns, e });
                        dp[0][ns][e] = dp[0][s][e] + 1;
                    }
                }
            }
        }
        if (c + 3 < M) {
            if (!mp[1][c + 1] && !mp[1][c + 2] && !mp[1][c + 3] && !mp[2][c + 1] && !mp[2][c + 2] && !mp[2][c + 3]) {
                for (int s = 0; s < (pow2[c + 1]); ++s) {
                    for (int e = 0; e < (pow2[c + 1]); ++e) {
                        if (dp[0][s][e] == -1)
                            continue;
                        const int ns = s | 0b111 << c + 1, ne = e | 0b111 << c + 1;
                        if (dp[0][ns][ne] == -1)
                            ex[0].push_back({ ns, ne });
                        dp[0][ns][ne] = dp[0][s][e] + 1;
                    }
                }
            }
        }
        if (!mp[0][c + 1] && !mp[0][c + 2] && !mp[1][c + 1] && !mp[1][c + 2] && !mp[2][c + 1] && !mp[2][c + 2]) {
            for (int s = 0; s < (pow2[c + 1]); ++s) {
                for (int e = 0; e < (pow2[c + 1]); ++e) {
                    if (dp[0][s][e] == -1)
                        continue;
                    const int ns = s | 0b11 << c + 1, ne = e | 0b11 << c + 1;
                    if (dp[0][ns][ne] == -1)
                        ex[0].push_back({ ns, ne });
                    dp[0][ns][ne] = dp[0][s][e] + 1;
                }
            }
        }
    }
    for (int r = 2; r < N - 1; ++r) {
        #ifdef DEBUG
        cnt_tc = 0;
        #endif
        int mx = 0;
        for (auto it = ex[0].begin(); it != ex[0].end(); ++it) {
            const int lst = it->first;
            const int tis = it->second;
            dfs(r, tis, lst, tis, 0, 0, 0);
        }
        for (auto it = ex[0].begin(); it != ex[0].end(); ++it)
            dp[0][it->first][it->second] = -1;
        ex[0].clear();
        for (auto it = ex[1].begin(); it != ex[1].end(); ++it) {
            if (mx - dp[1][it->first][it->second] <= M / 2 && dp[1][it->first][it->second] != -1) {
                if (dp[0][it->first][it->second] == -1)
                    ex[0].push_back({ it->first, it->second });
                dp[0][it->first][it->second] = dp[1][it->first][it->second];
            }
            dp[1][it->first][it->second] = -1;
        }
        ex[1].clear();
        #ifdef DEBUG
        // if (debug) cout << cnt_tc << '\n';
        #endif
    }
}

void output() {
    short ans = 0;
    for(pair<int, int> ind : ex[0])
        ans = max(dp[0][ind.first][ind.second], ans);
    cout << ans << '\n';
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    int T; cin >> T;
    while (T--) {
        cin >> N >> M;
        S = pow2[M];
        init();
        getMap();
        dynamicProgram();
        output();
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}