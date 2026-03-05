#include <iostream>
#include <vector>
#include <queue>
#include <string>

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
constexpr int lgmaxn = 18;

int n;

class St {
private:
    int fa[lgmaxn][maxn], dep[maxn];
public:
    inline void init(const int fa[], const int dep[]) {
        for (int i = 1; i <= n; ++i)
            this->fa[0][i] = fa[i];
        for (int k = 1; k < lgmaxn; ++k)
            for (int i = 1; i <= n; ++i)
                this->fa[k][i] = this->fa[k - 1][this->fa[k - 1][i]];
        for (int i = 1; i <= n; ++i)
            this->dep[i] = dep[i];
    }
    inline int lca(int x, int y) {
        if (dep[x] < dep[y])
            swap(x, y);
        for (int k = lgmaxn - 1; ~k; --k)
            if (dep[x] - (1 << k) >= dep[y])
                x = fa[k][x];
        if (x == y) return x;
        for (int k = lgmaxn - 1; ~k; --k)
            if (fa[k][x] != fa[k][y])
                x = fa[k][x], y = fa[k][y];
        return fa[0][x];
    }
}st;

class Tree {
private:
    int dep[maxn];
    vector<int> V[maxn];
public:
    int fa[maxn] = { }, h[maxn] = { }, g[maxn] = { };
    inline void connect(const int x, const int y) {
        V[x].push_back(y);
        V[y].push_back(x);
    }
    inline void construct() {
        queue<int> nds;
        nds.push(1), dep[1] = 1;
        while (!nds.empty()) {
            const int x = nds.front(); nds.pop();
            for (auto y : V[x])
                if (!fa[y] && y != 1) {
                    fa[y] = x;
                    dep[y] = dep[x] + 1;
                    h[y] += h[x], g[y] += g[x];
                    nds.push(y);
                }
        }
        st.init(fa, dep);
    }
}tree;

inline void input() {
    int m, x, y;
    string cows;
    string pref;
    cin >> n >> m >> cows;
    for (int i = 0; i < n; ++i)
        if (cows[i] == 'H') tree.h[i + 1] = true;
        else tree.g[i + 1] = true;
    for (int i = 1; i < n; ++i) {
        cin >> x >> y;
        tree.connect(x, y);
    }
    tree.construct();
    while (m--) {
        cin >> x >> y >> pref;
        const int lca = st.lca(x, y);
        if (pref == "H")
            cout << (tree.h[x] + tree.h[y] - tree.h[lca] - tree.h[tree.fa[lca]] ? 1 : 0);
            // cout << (tree.h[x] + tree.h[y] - tree.h[lca] * 2 + (cows[lca - 1] == 'H') ? 1 : 0);
        else cout << (tree.g[x] + tree.g[y] - tree.g[lca] - tree.g[tree.fa[lca]] ? 1 : 0);
        // else cout << (tree.g[x] + tree.g[y] - tree.g[lca] * 2 + (cows[lca - 1] == 'G') ? 1 : 0);
    }
}

int main() {
    #ifdef FIO
    constexpr char *READ_FILE_NAME = "milkvisits.in";
    constexpr char *WRITE_FILE_NAME = "milkvisits.out";
    FILE *READ_FILE = freopen(READ_FILE_NAME, "r", stdin);
    FILE *WRITE_FILE = freopen(WRITE_FILE_NAME, "w", stdout);
    #endif

    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    input();

    #ifndef TEST
    while (true);
    #endif

    return 0;
}