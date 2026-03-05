#include <cstdio>
#include <vector>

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

constexpr int maxn = 100010;
constexpr ll inf = 0x7fffffffffffffff;

void read(int &rtn) {
    char c = getchar();
    bool neg = false;
    rtn = 0;
    while (c < '0' || c > '9') {
        if (c == '-')
            neg = true;
        c = getchar();
    }
    while (c >= '0' && c <= '9')
        rtn = (rtn << 3) + (rtn << 1) + c - '0', c = getchar();
    if (neg) rtn *= -1;
}
void read(ll &rtn) {
    char c = getchar();
    bool neg = false;
    rtn = 0LL;
    while (c < '0' || c > '9') {
        if (c == '-')
            neg = true;
        c = getchar();
    }
    while (c >= '0' && c <= '9')
        rtn = (rtn << 3) + (rtn << 1) + c - '0', c = getchar();
    if (neg) rtn *= -1;
}

int n;
ll temper[maxn];
vector<int> V[maxn];

void input() {
    read(n);
    for (int i = 1; i <= n; ++i)
        V[i].clear();
    for (int i = 2, fa; i <= n; ++i)
        read(fa), V[fa].push_back(i);
    for (int i = 1; i <= n; ++i)
        read(temper[i]);
    for (int i = 1; i <= n; ++i)
        for (int v : V[i])
            temper[i] -= temper[v];
    for (int i = 1; i <= n; ++i)
        if (V[i].empty() && temper[i] > 0LL)
            temper[i] = 0LL;
}

ll dfs(const int x) {
    // printf("x:%d, tot:%d\n", x, tot);
    if (V[x].empty())
        return -temper[x];
    if (temper[x] < 0)
        return -1;
    bool con_leaf = false;
    ll mn = inf, offset = 0LL;
    for (int v : V[x]) {
        if (V[v].empty())
            con_leaf = true;
        const ll dfsv = dfs(v);
        if (!~dfsv) return -1;
        mn = min(dfsv, mn);
        offset -= dfsv;
    }
    // 0 >= temper[x] + offset >= -mn;
    const ll lft = temper[x] + offset;
    if (con_leaf && lft > 0)
        return lft + mn;
    if (lft > 0)
        return -1;
    return mn >= -lft ? -lft : -1;
}

int main() {
    // type in your program here
    // freopen("water/water2.in", "r", stdin);
    // auto file = freopen("water/my.out", "w", stdout);
    int T;
    read(T), read(T);
    while (T--) {
        input();
        ~dfs(1) ? puts("Huoyu") : puts("Shuiniao");
    }
    // fclose(file);

    #ifndef TEST
    while (true);
    #endif

    return 0;
}