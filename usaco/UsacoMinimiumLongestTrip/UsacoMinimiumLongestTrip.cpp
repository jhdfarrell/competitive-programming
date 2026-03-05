#include <iostream>
#include <vector>
#include <cstring>
#include <queue>
#include <cmath>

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
typedef unsigned long long ull;

using namespace std;

#ifdef DEBUG
constexpr bool debug = true;
#else
constexpr bool debug = false;
#endif

constexpr int maxn = 200010, maxm = 400010, maxlgn = 16;

struct Side {
    int u, v, tag, nxt;
};

struct Map {
    Side sides[maxm];
    int n_side, head[maxn] = {}, to[maxn] = {}, ans1[maxn] = {}, nxt[maxlgn][maxn];
    ull nxt_sum[maxlgn][maxn], nxt_prod[maxlgn][maxn], nxt_xor[maxlgn][maxn], nxt_hs[maxlgn][maxn], nxt_div[maxlgn][maxn];
    inline void init() {
        for (int i = 0; i < maxlgn; ++i)
            memset(nxt[i], 0, sizeof(nxt[i])),
            memset(nxt_sum[i], 0, sizeof(nxt_sum[i]));
    }
    inline void add(const int u, const int v, const int tag) {
        sides[++n_side] = { u,v,tag,head[u] };
        head[u] = n_side;
        ++to[v];
    }
}mp;

int n, m;

inline void input() {
    int u, v, tag;
    cin >> n >> m;
    while (m--) {
        cin >> u >> v >> tag;
        mp.add(v, u, tag);
    }
}

inline bool cmpLess(int a, int b) {
    for (int k = maxlgn - 1; ~k; --k)
        if (mp.nxt_sum[k][a] == mp.nxt_sum[k][b]
             && mp.nxt_prod[k][a] == mp.nxt_prod[k][b]
             && mp.nxt_xor[k][a] == mp.nxt_xor[k][b]
             && mp.nxt_hs[k][a] == mp.nxt_hs[k][b])
            a = mp.nxt[k][a], b = mp.nxt[k][b];
    return mp.nxt_sum[0][a] <= mp.nxt_sum[0][b];
}
inline void setNxt(const int u, const int v, const int tag) {
    mp.nxt[0][u] = v, mp.nxt_sum[0][u] = mp.nxt_prod[0][u] = mp.nxt_xor[0][u] = mp.nxt_hs[0][u] = tag;
    for (int k = 1; k < maxlgn; ++k)
        mp.nxt[k][u] = mp.nxt[k - 1][mp.nxt[k - 1][u]],
        mp.nxt_sum[k][u] = mp.nxt_sum[k - 1][u] + mp.nxt_sum[k - 1][mp.nxt[k - 1][u]],
        mp.nxt_prod[k][u] = mp.nxt_prod[k - 1][u] * (pow(10, k % 9) - 1) * mp.nxt_prod[k - 1][mp.nxt[k - 1][u]],
        mp.nxt_xor[k][u] = (mp.nxt_xor[k - 1][u] << k) * (ull)pow(121, k) ^ mp.nxt_xor[k - 1][mp.nxt[k - 1][u]],
        mp.nxt_hs[k][u] = mp.nxt_hs[k - 1][u] * (ull)pow(12221, k) + mp.nxt_hs[k - 1][mp.nxt[k - 1][u]] % 1376666666;
}
inline void compete(const int u, const int v, const int tag) {
    if (mp.ans1[v] + 1 > mp.ans1[u] || tag < mp.nxt_sum[0][u] || (mp.ans1[v] + 1 == mp.ans1[u] && tag == mp.nxt_sum[0][u] && cmpLess(v, mp.nxt[0][u])))
        mp.ans1[u] = mp.ans1[v] + 1, setNxt(u, v, tag);
}
inline void topo() {
    queue<int> S;
    for (int i = 1; i <= n; ++i) {
        if (!mp.to[i]) {
            S.push(i);
            mp.ans1[i] = 0;
        }
    }
    while(!S.empty()) {
        const int u = S.front(); S.pop();
        for (int side = mp.head[u]; side; side = mp.sides[side].nxt) {
            const int v = mp.sides[side].v, tag = mp.sides[side].tag;
            compete(v, u, tag);
            if (!--mp.to[v])
                S.push(v);
        }
    }
}

inline void output() {
    for (int i = 1; i <= n; ++i)
        cout << mp.ans1[i] << ' ' << mp.nxt_sum[maxlgn - 1][i] << '\n';
}

int main() {
    #ifdef FIO
    constexpr char *READ_FILE_NAME = "";
    constexpr char *WRITE_FILE_NAME = "";
    FILE *READ_FILE = freopen(READ_FILE_NAME, "r", stdin);
    FILE *WRITE_FILE = freopen(WRITE_FILE_NAME, "w", stdout);
    #endif

    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    mp.init();
    input();
    topo();
    output();

    #ifndef TEST
    while (true);
    #endif

    return 0;
}