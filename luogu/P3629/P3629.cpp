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

constexpr int maxn = 100010;

int n;
vector<pair<int, int>> V[maxn];

void dfsFarest(int x, int fa, int dist, int &farest_point, int &farest_dist) {
    if (dist > farest_dist)
        farest_dist = dist, farest_point = x;
    for (auto &v : V[x]) {
        if (v.first == fa) continue;
        dfsFarest(v.first, x, dist + v.second, farest_point, farest_dist);
    }
}

bool dfsMark(int x, int fa, int targ) {
    if (x == targ) return true;
    for (int i = 0; i < V[x].size(); ++i) {
        const auto &v = V[x][i];
        if (v.first == fa) continue;
        if (dfsMark(v.first, x, targ)) {
            V[x][i].second = -1;
            return true;
        }
    }
    return false;
}

int F[maxn], W[maxn];
void dp(int x, int fa) {
    F[x] = W[x] = 0;
    for (auto &vw : V[x]) {
        const int v = vw.first, w = vw.second;
        if (v == fa) continue;
        dp(v, x);
        W[x] = max(F[x] + F[v] + w, W[x]);
        W[x] = max(W[v], W[x]);
        F[x] = max(F[v] + w, F[x]);
    }
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    int k;
    cin >> n >> k;
    for (int i = 1, u, v; i < n; ++i)
        cin >> u >> v, V[u].push_back({ v, 1 }), V[v].push_back({ u, 1 });
    int sd, dis_sd = 0;
    dfsFarest(1, 0, 0, sd, dis_sd);
    int ed, dis_ed = 0;
    dfsFarest(sd, 0, 0, ed, dis_ed);
    if (k == 1)
        cout << (n - 1 << 1) - dis_ed + 1;
    else {
        dfsMark(sd, 0, ed);
        dp(sd, 0);
        cout << (n - 1 << 1) - dis_ed + 1 - W[sd] + 1;
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}