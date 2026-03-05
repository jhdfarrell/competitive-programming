#include <iostream>
#include <cstdio>
#include <vector>
#include <algorithm>
#include <functional>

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
// #define int ll

using namespace std;

#ifdef DEBUG
constexpr bool debug = true;
#else
constexpr bool debug = false;
#endif

constexpr int inf = 0x3f3f3f3f;
// constexpr ll inf = 0x3f3f3f3f3f3f3f3f;

struct Mat {
    vector<vector<int>> mt;
    Mat(const int n, const int m) {
        mt = vector<vector<int>>(n, vector<int>(m, inf));
        for (int i = 0; i < min(n, m); ++i)
            mt[i][i] = 0;
    }
    vector<int> operator()(const int i) const {
        return mt[i];
    }
    int operator()(const int i, const int j) const {
        return mt[i][j];
    }
    vector<int> &operator()(const int i) {
        return mt[i];
    }
    int &operator()(const int i, const int j) {
        return mt[i][j];
    }
    Mat operator*(const Mat &oth) {
        const int n = mt.size(), m = oth(0).size(), adj = mt[0].size();
        Mat rtn(n, m);
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < m; ++j)
                rtn(i, j) = inf;
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < m; ++j)
                for (int k = 0; k < adj; ++k)
                    rtn(i, j) = min(rtn(i, j), (*this)(i, k) + oth(k, j));
        return rtn;
    }
    void operator*=(const Mat &oth) {
        const int n = mt.size(), m = oth(0).size(), adj = mt[0].size();
        const Mat cpy = *this;
        (*this) = Mat(n, m);
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < m; ++j)
                (*this)(i, j) = inf;
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < m; ++j)
                for (int k = 0; k < adj; ++k)
                    (*this)(i, j) = min((*this)(i, j), cpy(i, k) + oth(k, j));
    }
    Mat operator^(const int p) {
        if (!p) return Mat(mt.size(), mt[0].size());
        if (p & 1) return *this * (*this * *this ^ p >> 1);
        return (*this * *this) ^ p >> 1;
    }
    void operator^=(const int p) {
        if (!p) *this = Mat(mt.size(), mt[0].size());
        else if (p & 1) *this *= (*this * (*this)) ^ p >> 1;
        else *this = (*this * *this) ^ p >> 1;
    }
};

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    int N, M, S, E, P, u, v, w;
    cin >> P >> M >> S >> E;
    --S, --E, N = 1000;
    vector<vector<int>> dis(N, vector<int>(N, inf));
    while (M--) {
        cin >> w >> u >> v;
        --u, --v;
        dis[u][v] = dis[v][u] = min(dis[u][v], w);
    }
    
    vector<bool> vis(N, false);
    function<void(int)> dfs = [&](int x) -> void {
        vis[x] = true;
        for (int v = 0; v < N; ++v)
            if (dis[x][v] < inf && !vis[v])
                dfs(v);
    };
    dfs(S);
    vector<int> lft;
    for (int i = 0; i < N; ++i)
        if (vis[i])
            lft.push_back(i);
    vector<int> proj(N, N + 1);
    for (int i = 0; i < N; ++i)
        if (*lower_bound(lft.begin(), lft.end(), i) == i)
            proj[i] = lower_bound(lft.begin(), lft.end(), i) - lft.begin();
    vector<vector<int>> tmp(lft.size(), vector<int>(lft.size(), inf));
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            if (proj[i] != N + 1 && proj[j] != N + 1)
                tmp[proj[i]][proj[j]] = dis[i][j];
    dis = tmp;
    N = lft.size(), S = proj[S], E = proj[E];
    
    Mat disp(N, N);
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            disp(i, j) = dis[i][j];
    cout << (disp ^ P)(S, E);
    
    #ifndef TEST
    while (true);
    #endif

    return 0;
}