#include <iostream>
#include <algorithm>
#include <cstring>
#include <string>
#include <vector>
#include <map>
#include <unordered_map>
#include <set>
#include <stack>
#include <queue>
#include <iomanip>
#include <cassert>
#define rep(i, l, r) for (int i = l; i <= r; ++i)
#define rev(i, r, l) for (int i = r; i >= l; --i)
using namespace std;
typedef long long ll;
typedef pair<int, int> pii;
typedef long double ld;

template <typename T>
inline void umin(T & rtn, const T val) {
    if (val < rtn) rtn = val;
}
template <typename T>
inline void umax(T &rtn, const T val) {
    if (val > rtn) rtn = val;
}

constexpr int maxn = 200010;
constexpr ll inf_ll = 0x7f7f7f7f7f7f7f7fLL;

int fa[maxn];
vector<int> V[maxn];

int sz[maxn], dep[maxn];
ll sum[maxn];
void construct(const int u) {
    sz[u] = dep[u] = 1;
    for (int v : V[u])
        construct(v), sum[u] += sum[v], sz[u] += sz[v], umax(dep[u], dep[v] + 1);
}

ll f[maxn], g[maxn];
ll dfs(const int u, const bool end) {
    if (!end) {
        for (int v : V[u])
            dfs(v, 0);
        ll rtn = 0LL;
        int cur = 0;
        for (int v : V[u]) {
            rtn += (cur + 1) * sum[v] + f[v];
            cur += sz[v] << 1;
        }
        return f[u] = rtn;
    }
    
    if (!V[u].size()) return 0LL;
    vector<ll> pre, suf;
    
    int cur = 0;
    ll tmp_sum = 0LL;
    for (int v : V[u]) {
        pre.emplace_back(tmp_sum += (cur + 1) * sum[v] + f[v]);
        cur += sz[v] << 1;
    }

    ll sum_sum = 0LL;
    reverse(V[u].begin(), V[u].end());
    suf.emplace_back(0LL);
    for (int v : V[u]) {
        suf.emplace_back(suf.back() + (sz[v] << 1) * sum_sum + f[v] + sum[v]);
        sum_sum += sum[v];
    }
    reverse(V[u].begin(), V[u].end());
    reverse(suf.begin(), suf.end());

    int mx_dep = 0;
    ll suf_sum = 0LL;
    for (int v : V[u])
        umax(mx_dep, dep[v]), suf_sum += sum[v];

    ll mn_rtn = inf_ll;
    int pre_sz = 0;
    for (int i = 0; i < V[u].size(); ++i) {
        const int v = V[u][i];
        const ll lst = (i ? pre[i - 1] : 0LL), nxt = suf[i + 1];
        suf_sum -= sum[v];
        if (dep[v] == mx_dep) {
            dfs(v, 1);
            const ll cur_rtn = lst + nxt + (pre_sz << 1) * suf_sum + (sz[u] - sz[v] - 1 << 1 | 1) * sum[v] + g[v];
            umin(mn_rtn, cur_rtn);
        }
        pre_sz += sz[v];
    }

    return g[u] = mn_rtn;
}

int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    #endif

    int n, C;
    cin >> n >> C;
    rep(i, 2, n) cin >> fa[i] >> sum[i], V[fa[i]].push_back(i);
    // n = 200000, C = 1;
    // rep(i, 2, n) fa[i] = 1, sum[i] = 100000000LL, V[1].push_back(i);
    construct(1);
    rep(u, 1, n) sort(V[u].begin(), V[u].end(), [](const int a, const int b) { return sz[a] * sum[b] < sz[b] * sum[a]; });

    if (!C) {
        cout << (n - 1 << 1) << ' ';
        cout << dfs(1, false) << '\n';
    } else {
        dfs(1, false);
        cout << (n - 1 << 1) - dep[1] + 1 << ' ';
        cout << dfs(1, true) << '\n';
    }

    return 0;
}