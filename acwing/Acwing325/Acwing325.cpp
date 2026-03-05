#include <iostream>
#include <cstdio>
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

constexpr int maxn = 10010;

int n;
vector<pair<int, int>> V[maxn];
vector<int> dp[maxn], pre_dp[maxn], suf_dp[maxn];

void clear() {
    for (int i = 1; i <= n; ++i)
        V[i].clear(), dp[i].clear(), pre_dp[i].clear(), suf_dp[i].clear();
}

void input() {
    int x, y;
    for (int i = 1; i <= n; ++i)
        V[i].push_back({ 0, 0 });
    for (int i = 2; i <= n; ++i) {
        cin >> x >> y;
        V[x].push_back({ i, y });
    }
}

int dfs1(const int x) {
    V[x].push_back({ 0, 0 });
    dp[x].resize(V[x].size());
    int mx = 0;
    for (int i = 1; i < V[x].size() - 1; ++i) {
        const auto &v = V[x][i];
        dp[x][i] = dfs1(v.first) + v.second;
        mx = max(dp[x][i], mx);
    }
    return mx;
}

int ans[maxn];
void dfs2(const int x, const int from_fa) {
    pre_dp[x].resize(V[x].size()), suf_dp[x].resize(V[x].size());
    pre_dp[x][0] = 0, suf_dp[x][V[x].size() - 1] = 0;
    for (int i = 1; i < V[x].size() - 1; ++i)
        pre_dp[x][i] = max(dp[x][i], pre_dp[x][i - 1]);
    for (int i = V[x].size() - 2; i; --i)
        suf_dp[x][i] = max(dp[x][i], suf_dp[x][i + 1]);
    for (int i = 1; i < V[x].size() - 1; ++i) {
        const auto &v = V[x][i];
        dfs2(v.first, max(max(pre_dp[x][i - 1], suf_dp[x][i + 1]), from_fa) + v.second);
    }
    ans[x] = max(pre_dp[x][V[x].size() - 2], from_fa);
}

void output() {
    for (int i = 1; i <= n; ++i)
        cout << ans[i] << '\n';
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    while (cin >> n) {
        clear();
        input();
        dfs1(1);
        dfs2(1, 0);
        output();
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}