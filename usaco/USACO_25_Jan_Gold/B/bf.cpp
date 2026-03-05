#include <iostream>
#include <algorithm>
#include <cstdlib>
#include <cstdio>
#include <string>
#include <vector>
#include <set>
#include <map>
#include <unordered_map>
#include <cassert>
using namespace std;
typedef long long ll;

constexpr int maxn = 110;

struct Unions {
    int fa[maxn], sz[maxn], rsz[maxn];
    Unions() {
        for (int i = 1; i < maxn; ++i)
            fa[i] = i, sz[i] = 1, rsz[i] = 0;
    }
    int find(int x) {
        return fa[x] == x ? x : fa[x] = find(fa[x]);
    }
    void merge(int x, int y) {
        x = find(x), y = find(y);
        if (x == y) return;
        if (sz[x] < sz[y])
            swap(x, y);
        fa[y] = x;
        sz[x] += sz[y];
        rsz[x] += rsz[y];
    }
} unions;

vector<int> V[maxn];

int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    #endif

    int n, m;
    string removal;
    cin >> n >> m;
    cin >> removal;
    removal = " " + removal;
    for (int i = 1, u, v; i <= m; ++i) {
        cin >> u >> v;
        if (u > v) swap(u, v);
        V[u].push_back(v);
    }

    for (int i = 1; i <= n; ++i)
        if (removal[i] == '1')
            for (int v : V[i])
                unions.merge(i, v);

    vector<ll> ans(n + 2, 0LL);
    auto compute = [](int sz) {
        return (ll)sz * (sz - 1LL) / 2LL;
    };

    vector<pair<bool, pair<int, int>>> edges;
    for (int i = 1; i <= n; ++i)
        for (int v : V[i]) {
            edges.push_back({ 1, { i, v } });
        }
    for (int i = 1; i <= n; ++i) {
        unions = Unions();
        for (auto &edge : edges)
            if (edge.first)
                unions.merge(edge.second.first, edge.second.second);
        ans[i] = 0LL;
        for (int j = 1; j <= n; ++j)
            if (unions.fa[j] == j)
                ans[i] += compute(unions.sz[j]);
        for (auto &edge : edges) {
            if (edge.second.first == i || edge.second.second == i)
                edge.first = 0;
        }
        if (removal[i] == '1') {
            for (auto &edge : edges) {
                int u = edge.second.first, v = edge.second.second;
                if (u != i && v != i)
                    edges.push_back({ 1, { min(u, v), max(u, v) } });
            }
        }
    }

    for (int i = 1; i <= n; ++i) {
        cout << ans[i] << '\n';
    }

    return 0;
}