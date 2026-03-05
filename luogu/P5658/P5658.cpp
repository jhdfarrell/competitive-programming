#include <iostream>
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

constexpr int maxn = 500010;

char val[maxn];
int n, fa[maxn], mini[maxn][2];
vector<int> V[maxn];

ll ans, cont[maxn];

void dfs(int x) {
    if (!fa[x]) mini[x][0] = 0, mini[x][1] = (val[x] == '(' ? x : 0), cont[x] = 0;
    else if (val[x] == '(')
        mini[x][0] = 0, mini[x][1] = x, cont[x] = cont[fa[x]];
    else if (val[fa[x]] == '(')
        mini[x][0] = fa[x], mini[x][1] = mini[fa[fa[x]]][1], cont[x] = cont[fa[x]] + cont[fa[mini[x][0]]] - cont[fa[fa[mini[x][0]]]] + 1;
    else mini[x][0] = mini[fa[x]][1], mini[x][1] = mini[fa[mini[fa[x]][1]]][1], cont[x] = cont[fa[x]] + (mini[x][0] ? cont[fa[mini[x][0]]] - cont[fa[fa[mini[x][0]]]] + 1 : 0);
    ans ^= (ll)x * cont[x];
    for (int v : V[x])
        dfs(v);
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    cin >> n;
    cin >> val + 1;
    for (int i = 2; i <= n; ++i)
        cin >> fa[i], V[fa[i]].push_back(i);
    dfs(1);
    cout << ans;

    #ifndef TEST
    while (true);
    #endif

    return 0;
}