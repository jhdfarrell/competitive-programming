#include <iostream>
#include <algorithm>
#include <cstring>
#include <vector>
#include <string>
#include <cstdio>
#include <queue>
#include <cmath>
using namespace std;
typedef long long ll;

inline void massert(const bool exp, const int id = 0) {
    if (!exp) {
        cout << "err: " << id << '\n';
        exit(1);
    }
}

constexpr int maxn = 200010, maxm = maxn << 1;

#define gc() getchar()
template <typename T>
inline void read(T &rtn) {
    char c = gc();
    while (c < '0' || c > '9')
        c = gc();
    rtn = 0;
    while (c >= '0' && c <= '9')
        rtn = (rtn << 3) + (rtn << 1) + c - '0', c = gc();
}

struct Map {
    struct Edge {
        int u, v, nxt;
    } edges[maxm];
    int cnt_edge = 1, head[maxn];
    inline void add(int u, int v) {
        edges[++cnt_edge] = { u, v, head[u] };
        head[u] = cnt_edge;
    }
} nodeMp, sideMp;

constexpr int mod = 1000000007;
constexpr int mmod(const ll x) {
    return x < mod ? x >= 0 ? x : x + mod >= 0 ? x + mod : (x % mod + mod) % mod : x - mod < mod ? x - mod : x % mod;
}

int specs[maxm];

int dfsans;
bool vis[maxm];
int stk[maxm], top;
void dfs(const int u) {
    stk[++top] = u;
    vis[u] = true;
    bool leaf = true;
    for (int vw = sideMp.head[u]; vw; vw = sideMp.edges[vw].nxt) {
        const int v = sideMp.edges[vw].v;
        if (vis[v]) continue;
        dfs(v), leaf = false;
    }
    if (leaf) {
        ++dfsans;
        // for (int i = 1; i <= top; ++i)
            // printf("%d ", stk[i]);
        // puts("");
    }
    // --top;
    vis[u] = false;
}

int main() {
    // ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    // freopen("traverse.in","r",stdin);
    // freopen("traverse.out","w",stdout);

    int c, T; read(c), read(T);
    auto inRange = [](const int x, const int l, const int r) {
        return x >= l && x <= r;
    };
    while (T--) {
        int n, m; read(n), read(m);
        nodeMp.cnt_edge = 1;
        for (int i = 1; i <= n; ++i)
            nodeMp.head[i] = 0;
        for (int i = 1, u, v; i < n; ++i)
            read(u), read(v), nodeMp.add(u, v), nodeMp.add(v, u);
        for (int i = 1; i <= m; ++i)
            read(specs[i]);

        if (inRange(c, 1, 3)) {
            sideMp.cnt_edge = 1;
            for (int i = 2; i <= nodeMp.cnt_edge; ++i)
                sideMp.head[i] = 0;
            for (int u = 1; u <= n; ++u) {
                vector<int> sides;
                for (int vw = nodeMp.head[u]; vw; vw = nodeMp.edges[vw].nxt)
                    sides.push_back(vw);
                for (int i = 0; i < sides.size(); ++i)
                    for (int j = 0; j < sides.size(); ++j)
                        if (i != j) {
                            constexpr int lft = 0xfffffffe;
                            sideMp.add(sides[i] & lft, sides[j] & lft);
                            // printf("(%d, %d), (%d, %d)\n", nodeMp.edges[sides[i] & lft].u, nodeMp.edges[sides[i] & lft].v, nodeMp.edges[sides[j] & lft].u, nodeMp.edges[sides[j] & lft].v);
                        }
            }
            dfsans = 0;
            dfs(specs[1] << 1);
            printf("%d\n", dfsans);
        } else if (inRange(c, 4, 6)) {

        } else if (inRange(c, 7, 10)) {

        } else if (inRange(c, 11, 12)) {

        } else if (inRange(c, 13, 14)) {

        } else if (inRange(c, 15, 15)) {

        } else if (inRange(c, 16, 17)) {

        } else if (inRange(c, 18, 18)) {
            puts("1");
        } else if (inRange(c, 19, 21)) {
            int prod = 1, prod_no_2 = 1;
            for (int i = 2; i <= n - 2; ++i)
                prod = prod * (ll)i % mod;
            for (int i = 2; i < n - 2; ++i)
                prod_no_2 = prod_no_2 * (ll)i % mod;
            int ans = 0;
            // printf("%d %d %d ", n - 2, prod, prod_no_2);
            for (int i = 1; i <= m; ++i)
                ans = mmod(ans + mmod(prod - ll(i - 1LL) * prod_no_2 % mod));
            printf("%d\n", int((ans % mod + mod) % mod));
        } else if (inRange(c, 22, 23)) {

        } else {

        }
    }

    return 0;
}
