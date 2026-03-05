#include <iostream>
#include <algorithm>
#include <cstring>
#include <string>
#include <cstdio>
#include <cstdlib>
#include <cassert>
#include <map>
#include <set>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <stack>
#include <functional>
#include <queue>
using namespace std;

#define ONLINE_JUDGE

#define fi first
#define se second
typedef long long ll;
typedef unsigned long long ull;
#define int ll

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int T;
    cin >> T;
    while (T--) {
        int n, m, k, l;
        cin >> n >> m >> k >> l;
        ++k;
        vector<vector<int>> V(n * 2 + 1, vector<int>());

        vector<int> flows(k * 2 + 1, 0), dests(l * 2 + 1, 0);
        flows[1] = 1;
        for (int i = 2; i <= k; ++i)
            cin >> flows[i];
        for (int i = 1; i <= l; ++i)
            cin >> dests[i];
        for (int i = 1, u, v; i <= m; ++i) {
            cin >> u >> v;
            V[u].push_back(v);
            V[v].push_back(u);
        }

        queue<int> que;
        que.push(1);
        vector<int> dis(n * 2 + 1, 0);
        dis[1] = 1;
        while (!que.empty()) {
            const int u = que.front();
            que.pop();
            for (int v : V[u]) {
                if (dis[v] == 0) {
                    dis[v] = dis[u] + 1;
                    que.push(v);
                }
            }
        }

        bool valid = false;
        for (int i = 1; i <= l; ++i)
            valid |= dis[dests[i]];
        if (!valid) {
            for (int i = 2; i <= n; ++i)
                cout << 0;
            cout << '\n';
            continue;
        }

        auto bfs = [&](int s, int min_dis, int max_dis, bool rev, set<int>& S) {
            if (dis[s] < min_dis || dis[s] > max_dis)
                return;
            queue<int> que;
            que.push(s);
            S.insert(s);
            while (!que.empty()) {
                const int u = que.front();
                que.pop();
                for (int v : V[u]) {
                    if (dis[v] < min_dis || dis[v] > max_dis)
                        continue;
                    if (S.find(v) != S.end())
                        continue;
                    if (!rev && dis[v] == dis[u] + 1 || rev && dis[v] == dis[u] - 1) {
                        que.push(v);
                        S.insert(v);
                    }
                }
            }
        };

        vector<set<int>> double_reach(k + 1, set<int>());

        sort(flows.begin() + 1, flows.begin() + k + 1, [&](int a, int b) { return dis[a] < dis[b]; });
        for (int i = 1; i < k; ++i) {
            if (dis[flows[i]] == dis[flows[i + 1]]) {
                valid = false;
                break;
            }
            set<int> forward, backward;
            bfs(flows[i], dis[flows[i]], dis[flows[i + 1]], false, forward);
            bfs(flows[i + 1], dis[flows[i]], dis[flows[i + 1]], true, backward);

            if (forward.find(flows[i + 1]) == forward.end()) {
                valid = false;
                break;
            }

            for (int x : forward) {
                if (backward.find(x) != backward.end()) {
                    double_reach[i].insert(x);
                }
            }
        }

        set<int> forward, backward;
        bfs(flows[k], dis[flows[k]], n + 2, false, forward);
        for (int i = 1; i <= l; ++i) {
            const int x = dests[i];
            bfs(x, dis[flows[k]], dis[x], true, backward);
        }

        if (backward.find(flows[k]) == backward.end() || !valid) {
            for (int i = 2; i <= n; ++i)
                cout << 0;
            cout << '\n';
            continue;
        }

        for (int x : forward)
            if (backward.find(x) != backward.end())
                double_reach[k].insert(x);

        for (int e = 2; e <= n; ++e) {
            int lt = 1, rt = k;
            while (lt <= rt) {
                const int mid = lt + rt >> 1;
                if (dis[flows[mid]] <= dis[e])
                    lt = mid + 1;
                else
                    rt = mid - 1;
            }
            const int lower = lt - 1;

            assert(lower >= 1 && lower <= k);

            if (flows[lower] == e) {
                cout << 1;
                continue;
            } else if (dis[flows[lower]] == dis[e]) {
                cout << 0;
                continue;
            }

            if (double_reach[lower].find(e) != double_reach[lower].end()) {
                cout << 1;
            } else {
                cout << 0;
            }
        }
        cout << '\n';
    }

    return 0;
}
