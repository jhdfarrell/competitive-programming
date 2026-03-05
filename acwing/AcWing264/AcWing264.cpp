#include <iostream>
#include <vector>
#include <algorithm>
#include <map>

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

constexpr int maxn = 200010;

int N, K;
vector<pair<int, int>> V[maxn];

void input() {
    cin >> N >> K;
    for (int i = 1, u, v, w; i < N; ++i)
        cin >> u >> v >> w, ++u, ++v, V[u].push_back({ v, w }), V[v].push_back({ u, w });
}

bool vis[maxn];
int countSize(const int x, const int fa = 0) {
    int rtn = 1;
    for (auto v : V[x]) {
        if (vis[v.first] || v.first == fa) continue;
        rtn += countSize(v.first, x);
    }
    return rtn;
}
int findCenter(const int x, const int fa, const int tot_sz, int &centre, int &centre_weight) {
    int cur_size = 1, mx_sub_size = 0;
    for (auto v : V[x]) {
        if (vis[v.first] || v.first == fa) continue;
        const int sub_size = findCenter(v.first, x, tot_sz, centre, centre_weight);
        cur_size += sub_size;
        mx_sub_size = max(sub_size, mx_sub_size);
    }
    if (max(tot_sz - cur_size, mx_sub_size) < centre_weight)
        centre = x, centre_weight = max(tot_sz - cur_size, mx_sub_size);
    return cur_size;
}

map<ll, int> nsides_by_sumval;

void updateAns(const int x, const int fa, const ll cur_sumval, const int depth, int &ans) {
    if (cur_sumval > K) return;
    if (nsides_by_sumval.find(K - cur_sumval) != nsides_by_sumval.end())
        ans = min(nsides_by_sumval[K - cur_sumval] + depth, ans);
    for (pair<int, int> v : V[x]) {
        if (vis[v.first] || v.first == fa) continue;
        updateAns(v.first, x, cur_sumval + v.second, depth + 1, ans);
    }
}
void recordSumval(const int x, const int fa, const ll cur_sumval, const int depth) {
    if (cur_sumval > K) return;
    if (nsides_by_sumval.find(cur_sumval) != nsides_by_sumval.end())
        nsides_by_sumval[cur_sumval] = min(depth, nsides_by_sumval[cur_sumval]);
    else nsides_by_sumval[cur_sumval] = depth;
    for (pair<int, int> v : V[x]) {
        if (vis[v.first] || v.first == fa) continue;
        recordSumval(v.first, x, cur_sumval + v.second, depth + 1);
    }
}

void dfsOutline(int x, int &ans) {
    int centre = 0, centre_weight = N;
    findCenter(x, 0, countSize(x), centre, centre_weight);
    x = centre;
    
    nsides_by_sumval[0LL] = 0;
    for (auto v : V[x]) {
        if (vis[v.first]) continue;
        updateAns(v.first, x, v.second, 1, ans);
        recordSumval(v.first, x, v.second, 1);
    }
    nsides_by_sumval.clear();
    
    vis[x] = true;
    for (auto v : V[x]) {
        if (vis[v.first]) continue;
        dfsOutline(v.first, ans);
    }
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    int ans = 0x3fffffff;
    input();
    dfsOutline(1, ans);
    cout << (ans == 0x3fffffff ? -1 : ans);

    #ifndef TEST
    while (true);
    #endif

    return 0;
}