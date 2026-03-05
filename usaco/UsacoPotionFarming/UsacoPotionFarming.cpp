#include <iostream>
#include <algorithm>
#include <vector>

#ifdef ONLINE_JUDGE
#define TEST
#else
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

constexpr int maxn = 100010;

int N, p[maxn];
vector<int> V[maxn];

int n_leaf[maxn], val[maxn];

void input() {
    cin >> N;
    for (int i = 1; i <= N; ++i)
        cin >> p[i];
    for (int i = 1, u, v; i < N; ++i) {
        cin >> u >> v;
        V[u].push_back(v);
        V[v].push_back(u);
    }
}

int countLeaves(const int x, const int fa = 0) {
    n_leaf[x] = (V[x].size() == 1 && fa);
    for (int v : V[x]) {
        if (v == fa)
            continue;
        n_leaf[x] += countLeaves(v, x);
    }
    return n_leaf[x];
}

void addVal(const int tot_leaf) {
    for (int i = 1; i <= tot_leaf; ++i)
        ++val[p[i]];
}

int countAns(const int x, const int fa = 0) {
    if (V[x].size() == 1 && fa)
        return min(val[x], 1);
    int rtn = 0;
    for (int v : V[x]) {
        if (v == fa)
            continue;
        rtn += countAns(v, x);
    }
    return min(rtn + val[x], n_leaf[x]);
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif
    
    // type in your program here
    input();
    addVal(countLeaves(1));
    cout << countAns(1);

    #ifndef TEST
    while (true);
    #endif

    return 0;
}