#include <iostream>
#include <algorithm>
#include <vector>

#ifdef ONLINE_JUDGE
#define TEST
#else
#define TEST
#endif

#ifdef TEST
// #define FIO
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

inline int ceilLog2(int x) {
    if (x <= 0) return 0;
    bool flag = false;
    int rtn = 0;
    while (x != 1)
        flag |= (x & 1), x >>= 1, ++rtn;
    return rtn + flag;
}

int n;
vector<int> V[maxn];

inline void input() {
    cin >> n;
    for (int i = 1, a, b; i < n; ++i) {
        cin >> a >> b;
        V[a].push_back(b);
        V[b].push_back(a);
    }
}

int ans = 0;
void dfs(const int x = 1, const int fa = 0) {
    ans += ceilLog2(V[x].size() - (x != 1) + 1) + V[x].size() - (x != 1);
    for (int i = 0; i < V[x].size(); ++i)
        if (V[x][i] != fa)
            dfs(V[x][i], x);
}

int main() {
    #ifdef FIO
    constexpr char *READ_FILE_NAME = ".in";
    constexpr char *WRITE_FILE_NAME = ".out";
    FILE *READ_FILE = freopen(READ_FILE_NAME, "r", stdin);
    FILE *WRITE_FILE = freopen(WRITE_FILE_NAME, "w", stdout);
    #endif

    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif
    
    // type in your program here
    input();
    dfs();
    cout << ans;

    #ifndef TEST
    while (true);
    #endif

    return 0;
}