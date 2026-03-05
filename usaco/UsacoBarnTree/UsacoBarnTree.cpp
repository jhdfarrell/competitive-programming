#include <iostream>
#include <vector>
#include <tuple>
#include <algorithm>

#ifdef ONLINE_JUDGE
#define TEST
#else
#define TEST
#endif

typedef long long ll;

using namespace std;

constexpr int maxn = 200005;

int n, fa[maxn];
ll avr, sum[maxn], expt[maxn];
vector<int> V[maxn];

void input() {
    int u, v;
    
    cin >> n;
    
    for (int i = 1; i <= n; ++i) {
        cin >> sum[i];
        avr += sum[i];
    }
    avr /= n;
    
    for (int i = 1; i < n; ++i) {
        cin >> u >> v;
        V[u].push_back(v), V[v].push_back(u);
    }
}

void construct(const int x, const int fa = 0) {
    expt[x] = avr;
    for (int v : V[x]) {
        if (v != fa) {
            construct(v, x);
            sum[x] += sum[v];
            expt[x] += expt[v];
        }
    }
}

struct OutputLine { int u, v; ll val; };
vector<OutputLine> ans;
bool cmpSum(const int &aa, const int &bb) {
    return sum[aa] - expt[aa] >= sum[bb] - expt[bb];
}
void dfs(const int x, const int fa = 0) {
    sort(V[x].begin(), V[x].end(), cmpSum);
    for (int v : V[x]) {
        if (v != fa) {
            if (sum[v] < expt[v]) {
                ans.push_back({ x,v,expt[v] - sum[v] });
                sum[v] += expt[v] - sum[v];
            }
            dfs(v, x);
        }
    }
    if (sum[x] > expt[x]) {
        ans.push_back({ x,fa,sum[x] - expt[x] });
        sum[x] = expt[x];
    }
}

void output() {
    cout << ans.size() << '\n';
    for (OutputLine line : ans)
        cout << line.u << ' ' << line.v << ' ' << line.val << '\n';
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    input();
    construct(1);
    dfs(1);
    output();

    #ifndef TEST
    while (true);
    #endif

    return 0;
}