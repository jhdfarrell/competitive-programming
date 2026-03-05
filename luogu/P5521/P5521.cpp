#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

constexpr int maxn = 100010;

int fa[maxn];
vector<int> V[maxn];

int val[maxn], mx[maxn];
void dfs(const int u) {
    for (int v : V[u])
        dfs(v);
    sort(V[u].begin(), V[u].end(),
        [](const int a, const int b) { return mx[a] - val[a] > mx[b] - val[b];
    });
    int sum = 0;
    for (int v : V[u]) {
        mx[u] = max(mx[u], sum + mx[v]);
        sum += val[v];
    }
    mx[u] = max(mx[u], sum + val[u]);
}

int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    #endif

    int n;
    cin >> n;
    for (int i = 2; i <= n; ++i)
        cin >> fa[i], V[fa[i]].push_back(i);
    for (int i = 1; i <= n; ++i)
        cin >> val[i];
    dfs(1);
    for (int i = 1; i <= n; ++i)
        cout << mx[i] << ' ';

    return 0;
}