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
// #define int ll

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int T;
    cin >> T;
    while (T--) {
        int n, m, n_flowers, n_dests;
        cin >> n >> m >> n_flowers >> n_dests;
        vector<vector<int>> V(n * 2 + 1, vector<int>());
        n_flowers += 1;
        vector<int> flowers(n_flowers * 2 + 1, 0), dests(n_dests * 2 + 1, 0);

        flowers[1] = 1;
        for (int i = 2; i <= n_flowers; ++i)
            cin >> flowers[i];
        for (int i = 1; i <= n_dests; ++i)
            cin >> dests[i];

        for (int i = 1; i <= m; ++i) {
            int u, v;
            cin >> u >> v;
            V[u].push_back(v);
            V[v].push_back(u);
        }

        vector<int> d(n * 2 + 1, 0);
        queue<int> que;
        que.push(1);
        d[1] = 1;
        while (!que.empty()) {
            const int u = que.front();
            que.pop();
            for (int v : V[u]) {
                if (d[v])
                    continue;
                d[v] = d[u] + 1;
                que.push(v);
            }
        }

        bool valid = false;
        for (int i = 1; i <= n_dests; ++i) {
            if (d[dests[i]] != 0) {
                valid = true;
                break;
            }
        }

        if (!valid) {
            for (int i = 2; i <= n; ++i)
                cout << 0;
            cout << '\n';
            continue;
        }

        auto bfs = [&](int s, int d_min, int d_max, bool rev, set<int>& rtn) {
            queue<int> que;
            que.push(s);
            if (rtn.find(s) != rtn.end())
                return;
            rtn.insert(s);
            while (!que.empty()) {
                const int u = que.front();
                que.pop();
                for (int v : V[u]) {
                    if (d[v] < d_min || d[v] > d_max)
                        continue;
                    if (rtn.find(v) != rtn.end())
                        continue;
                    if (!rev && d[v] == d[u] + 1 || rev && d[v] == d[u] - 1) {
                        que.push(v);
                        rtn.insert(v);
                    }
                }
            }
        };

        vector<set<int>> double_reach(n_flowers + 1, set<int>());

        sort(flowers.begin() + 1, flowers.begin() + n_flowers + 1, [&d](int a, int b) { return d[a] < d[b]; });
        valid = true;
        for (int i = 1; i < n_flowers; ++i) {
            if (d[flowers[i]] == d[flowers[i + 1]]) {
                valid = false;
                break;
            }

            set<int> reach_i, reach_ip1;
            bfs(flowers[i], d[flowers[i]], d[flowers[i + 1]], false, reach_i);
            bfs(flowers[i + 1], d[flowers[i]], d[flowers[i + 1]], true, reach_ip1);
            assert((reach_i.find(flowers[i + 1]) != reach_i.end()) == (reach_ip1.find(flowers[i]) != reach_ip1.end()));

            if (reach_i.find(flowers[i + 1]) == reach_i.end()) {
                valid = false;
                break;
            }

            for (int x : reach_i) {
                if (reach_ip1.find(x) != reach_ip1.end()) {
                    double_reach[i].insert(x);
                }
            }
        }

        if (!valid) {
            for (int i = 2; i <= n; ++i)
                cout << 0;
            cout << '\n';
            continue;
        }

        set<int> reach_final_flower;
        bfs(flowers[n_flowers], d[flowers[n_flowers]], n, false, reach_final_flower);

        set<int> reach_dests;
        for (int i = 1; i <= n_dests; ++i) {
            const int dest = dests[i];
            if (d[dest] == 0 || d[dest] < d[n_flowers])
                continue;
            bfs(dest, d[flowers[n_flowers]], d[dest], true, reach_dests);
        }

        for (int x : reach_final_flower) {
            if (reach_dests.find(x) != reach_dests.end()) {
                double_reach[n_flowers].insert(x);
            }
        }

        if (reach_dests.find(flowers[n_flowers]) == reach_dests.end()) {
            for (int i = 2; i <= n; ++i)
                cout << 0;
            cout << '\n';
            continue;
        }

        for (int extra = 2; extra <= n; ++extra) {
            if (d[extra] == 0) {
                cout << 0;
                continue;
            }

            int lt = 1, rt = n_flowers;
            while (lt <= rt) {
                const int mid = lt + rt >> 1;
                if (d[extra] >= d[flowers[mid]])
                    lt = mid + 1;
                else
                    rt = mid - 1;
            }
            const int fst = lt - 1;
            assert(d[extra] >= d[flowers[fst]]);

            if (extra == flowers[fst]) {
                cout << 1;
                continue;
            } else if (d[extra] == d[flowers[fst]]) {
                cout << 0;
                continue;
            }

            if (double_reach[fst].find(extra) != double_reach[fst].end()) {
                cout << 1;
            } else {
                cout << 0;
            }
        }
        cout << '\n';
    }

    return 0;
}
