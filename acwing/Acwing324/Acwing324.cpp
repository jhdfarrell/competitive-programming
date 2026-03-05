#include <iostream>
#include <cstdio>
#include <string>
#include <map>
#include <sstream>
#include <algorithm>
#include <cstring>

#ifndef ONLINE_JUDGE
// #define ONLINE_JUDGE
#endif

#ifdef ONLINE_JUDGE
#define TEST
#endif
#ifndef TEST
#define DEBUG
#endif

typedef long long ll;
#define int ll

using namespace std;

#ifdef DEBUG
constexpr bool debug = true;
#else
constexpr bool debug = false;
#endif

constexpr int maxn = 210;
constexpr ll inf = 0x3fffffffffffffff;

int cnt_mp;
map<string, int> mp;

int n, m, n_son[maxn], sons[maxn][maxn], fa[maxn];
int cost[maxn];

void init() {
    cnt_mp = 0;
    mp.clear();
    for (int i = 0; i < maxn; ++i)
        n_son[i] = fa[i] = 0;
}

bool setStream(stringstream &stream) {
    string line;
    getline(cin, line);
    if (line == "#")
        return false;
    stream.clear();
    stream.str(line);
    return true;
}

void assignIndex(int &ind, string &str) {
    if (mp.find(str) == mp.end())
        ind = mp[str] = ++cnt_mp;
    else ind = mp[str];
}

bool input() {
    int ind, indv;
    string str, v;
    stringstream stream;

    if (!setStream(stream))
        return false;
    stream >> n >> m;
    for (int i = 1; i <= n; ++i) {
        setStream(stream);
        stream >> str, assignIndex(ind, str);
        stream >> cost[ind];
        while (stream >> str) {
            assignIndex(indv, str);
            sons[ind][++n_son[ind]] = indv;
            fa[indv] = ind;
        }
    }
    
    return true;
}

void superSource() {
    for (int i = 1; i <= n; ++i)
        if (!fa[i])
            sons[0][++n_son[0]] = i;
    cost[0] = inf;
}

ll dp[maxn][maxn];
int dfs(const int x) {
    int sz = 1;
    memset(dp[x], 0x3f, sizeof(dp[x]));
    dp[x][0] = 0;
    for (int i = 1; i <= n_son[x]; ++i) {
        const int v = sons[x][i];
        const int vsz = dfs(v);
        sz += vsz;
        for (int j = sz; j; --j) {
            for (int k = 1; k <= vsz && k <= j; ++k) {
                dp[x][j] = min(dp[x][j - k] + dp[v][k], dp[x][j]);
            }
        }
    }
    dp[x][sz] = cost[x];
    return sz;
}

void output() {
    ll mn = inf;
    for (int i = m; i <= n; ++i)
        mn = min(dp[0][i], mn);
    cout << mn << '\n';
}

signed main() {
    // #ifdef TEST
    // ios::sync_with_stdio(0);
    // cin.tie(0), cout.tie(0);
    // #endif

    // type in your program here
    while (true) {
        init();
        if (!input())
            break;
        superSource();
        dfs(0);
        output();
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}