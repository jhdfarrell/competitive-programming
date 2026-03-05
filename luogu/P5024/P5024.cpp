#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

constexpr int maxn = 100010, mlg = 18;
constexpr ll infll = 0x3f3f3f3f3f3f3f3f;

struct Mat {
    ll mat[2][2];
    inline void init(const ll tot_0, const ll tot_1, const ll v_1, const ll v_mn) {
        mat[0][0] = infll, mat[1][0] = tot_0 - v_1;
        mat[0][1] = mat[1][1] = tot_1 - v_mn;
    }
    inline const ll operator()(const int x, const int y) const {
        return mat[x][y];
    }
    inline ll &operator()(const int x, const int y) {
        return mat[x][y];
    }
    Mat operator*(const Mat &oth) const {
        Mat rtn;
        rtn(0, 0) = min((*this)(0, 0) + oth(0, 0), (*this)(0, 1) + oth(1, 0));
        rtn(0, 1) = min((*this)(0, 0) + oth(0, 1), (*this)(0, 1) + oth(1, 1));
        rtn(1, 0) = min((*this)(1, 0) + oth(0, 0), (*this)(1, 1) + oth(1, 0));
        rtn(1, 1) = min((*this)(1, 0) + oth(0, 1), (*this)(1, 1) + oth(1, 1));
        return rtn;
    }
};

struct Vec {
    ll vec[2];
    inline Vec(const ll e_0, const ll e_1) {
        vec[0] = e_0, vec[1] = e_1;
    }
    inline ll operator()(const int x) const {
        return vec[x];
    }
    inline ll &operator()(const int x) {
        return vec[x];
    }
    inline void operator*=(const Mat &oth) {
        const ll n0 = min(vec[0] + oth(0, 0), vec[1] + oth(1, 0));
        const ll n1 = min(vec[0] + oth(0, 1), vec[1] + oth(1, 1));
        vec[0] = n0, vec[1] = n1;
    }
};

struct Edge {
    int u, v, nxt;
} edges[maxn << 1];
int cnt_edge = 1, head[maxn];
inline void add(const int u, const int v) {
    edges[++cnt_edge] = { u, v, head[u] };
    head[u] = cnt_edge;
}

int n, p[maxn];

int st_fa[mlg][maxn];
Mat st_mt[mlg][maxn];

int dep[maxn];
ll dp[maxn][2];
void dfs(const int u, const int fa) {
    dep[u] = dep[fa] + 1, st_fa[0][u] = fa;
    dp[u][0] = 0, dp[u][1] = p[u];
    for (int vw = head[u]; vw; vw = edges[vw].nxt) {
        const int v = edges[vw].v;
        if (v == fa) continue;
        dfs(v, u), dp[u][0] += dp[v][1], dp[u][1] += min(dp[v][0], dp[v][1]);
    }
    for (int vw = head[u]; vw; vw = edges[vw].nxt) {
        const int v = edges[vw].v;
        if (v == fa) continue;
        st_mt[0][v].init(dp[u][0], dp[u][1], dp[v][1], min(dp[v][0], dp[v][1]));
    }
}

int lg2[maxn];
inline void initSt() {
    lg2[0] = -1;
    for (int i = 1; i <= n; ++i)
        lg2[i] = lg2[i >> 1] + 1;
    for (int k = 1; k < mlg; ++k)
        for (int i = 1; i <= n; ++i)
            st_fa[k][i] = st_fa[k - 1][st_fa[k - 1][i]],
            st_mt[k][i] = st_mt[k - 1][i] * st_mt[k - 1][st_fa[k - 1][i]];
}
inline int getLca(int x, int y) {
    if (dep[x] < dep[y]) swap(x, y);
    for (int k = lg2[dep[x] - dep[y]]; ~k; k = lg2[dep[x] - dep[y]])
        x = st_fa[k][x];
    if (x == y) return x;
    for (int k = mlg - 1; ~k; --k)
        if (st_fa[k][x] != st_fa[k][y])
            x = st_fa[k][x], y = st_fa[k][y];
    return st_fa[0][x];
}
inline void advance(int x, int y, Vec &e) {
    for (int k = lg2[dep[x] - dep[y]]; ~k; k = lg2[dep[x] - dep[y]])
        e *= st_mt[k][x], x = st_fa[k][x];
}
inline void advanceTill(int &x, int y, Vec &e) {
    for (int k = lg2[dep[x] - dep[y] - 1]; ~k; k = lg2[dep[x] - dep[y] - 1])
        e *= st_mt[k][x], x = st_fa[k][x];
}

int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    #endif

    int q;
    string waste;
    cin >> n >> q >> waste;
    for (int i = 1; i <= n; ++i)
        cin >> p[i];
    for (int i = 1, u, v; i < n; ++i)
        cin >> u >> v, add(u, v), add(v, u);
    dfs(1, 0), initSt();
    for (int i = 1, a, x, b, y; i <= q; ++i) {
        cin >> a >> x >> b >> y;
        const int lca = getLca(a, b);
        if (!x && !y && (lca == a && dep[b] == dep[a] + 1 || lca == b && dep[a] == dep[b] + 1)) {
            cout << "-1\n";
            continue;
        }
        if (lca == a || lca == b) {
            if (b == lca) swap(a, b), swap(x, y);
            Vec vec_b(y ? infll : dp[b][0], y ? dp[b][1] : infll);
            advance(b, a, vec_b);
            Vec vec_a(x ? infll : vec_b(0), x ? vec_b(1) : infll);
            advance(a, 1, vec_a);
            cout << min(vec_a(0), vec_a(1)) << '\n';
            continue;
        }
        Vec vec_a(x ? infll : dp[a][0], x ? dp[a][1] : infll);
        advanceTill(a, lca, vec_a);
        Vec vec_b(y ? infll : dp[b][0], y ? dp[b][1] : infll);
        advanceTill(b, lca, vec_b);
        Vec vec_lca (
            dp[lca][0] - dp[a][1] - dp[b][1] + vec_a(1) + vec_b(1),
            dp[lca][1] - min(dp[a][0], dp[a][1]) - min(dp[b][0], dp[b][1]) + min(vec_a(0), vec_a(1)) + min(vec_b(0), vec_b(1))
        );
        advance(lca, 1, vec_lca);
        cout << min(vec_lca(0), vec_lca(1)) << '\n';
    }

    return 0;
}