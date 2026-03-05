#include <iostream>
#include <cstdio>
#include <vector>
#include <algorithm>
#include <queue>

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

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    constexpr int maxl = 1000000;
    int n, p, k;
    cin >> n >> p >> k;
    vector<vector<pair<int, int>>> V(n + 1);
    for (int i = 1, a, b, l; i <= p; ++i)
        cin >> a >> b >> l, V[a].push_back({ b, l }), V[b].push_back({ a, l });
    int lt = 0, rt = maxl, mid;
    while (lt <= rt) {
        mid = lt + rt >> 1;
        auto check = [&](const int lim)->bool {
            deque<pair<int, int>> que;
            vector<int> dis(n + 1, k + 1);
            que.push_back({ 1, 0 });
            dis[1] = 0;
            while (!que.empty()) {
                const int u = que.front().first, cur = que.front().second;
                que.pop_front();
                if (dis[u] < cur) continue;
                dis[u] = cur;
                if (u == n) return true;
                for (auto &p : V[u]) {
                    if (p.second > lim) {
                        if (cur + 1 > k || dis[p.first] <= cur + 1) continue;
                        que.push_back({ p.first, cur + 1 });
                        dis[p.first] = cur + 1;
                    } else {
                        if (dis[p.first] <= cur) continue;
                        que.push_front({ p.first, cur });
                        dis[p.first] = cur;
                    }
                }
            }
            return false;
        };
        if (check(mid))
            rt = mid - 1;
        else lt = mid + 1;
    }
    cout << (rt + 1 > 1000000 ? -1 : rt + 1);

    #ifndef TEST
    while (true);
    #endif

    return 0;
}