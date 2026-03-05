// #include <bits/stdc++.h>
#include <algorithm>
#include <iostream>
#include <iomanip>
#include <set>
#include <map>
#include <unordered_map>
#include <vector>
#include <functional>
#include <cstdlib>
#include <cmath>
#include <cassert>
#include <stack>
#include <queue>
using namespace std;
typedef long long ll;

inline void massert(const bool exp) {
    if (!exp) {
#ifndef ONLINE_JUDGE
        while (1);
#endif
        return;
    }
}

constexpr int mod = 1000000007;
inline int mmod(const int x) {
    return x < mod ? x >= 0 ? x : x + mod >= 0 ? x + mod : (x % mod + mod) % mod : x - mod < mod ? x - mod : x % mod;
}

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int T; cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        vector<int> p(n + 1, 0);
        vector<vector<int>> V(n + 1, vector<int>());
        for (int i = 2; i <= n; ++i) {
            cin >> p[i];
            V[p[i]].push_back(i);
        }

        vector<int> dep(n + 1, 0);
        vector<int> width_by_dep(n + 1, 0);
        vector<vector<int>> nodes_by_dep(n + 1, vector<int>());
        dep[1] = 1;
        function<void(int)> dfs = [&V, &dep, &width_by_dep, &nodes_by_dep, &dfs](int u) -> void {
            ++width_by_dep[dep[u]];
            nodes_by_dep[dep[u]].push_back(u);
            for (int v : V[u]) {
                dep[v] = dep[u] + 1;
                dfs(v);
            }
        };
        dfs(1);

        int max_dep = 0;
        for (int d = 0; d <= n; ++d) {
            bool break_now = false;
            for (int u : nodes_by_dep[d])
                break_now |= V[u].empty();
            if (break_now) {
                max_dep = d;
                break;
            }
        }

        vector<int> f(n + 1, 0);
        f[0] = 1;
        int d = 1;
        for (int cnt = 0; d <= max_dep; ) {
            const int w = width_by_dep[d];
            int k = 1;
            for (++d; d <= max_dep && width_by_dep[d] == w; ++d)
                ++k;

            vector<int> g(n + 1, 0);
            for (int i = 0; i <= n; ++i) {
                g[i] = f[i];
                if (i - w >= 0)
                    g[i] += g[i - w];
            }

            int first_meet = m + 1;
            for (int i = m; i >= max(cnt + m - n, 0); --i) {
                if (first_meet < m + 1 && i < cnt + m - n + w * k)
                    break;
                if (i - w * (k + 1) < 0)
                    f[i] = (g[i] >= 1);
                else
                    f[i] = (g[i] - g[i - w * (k + 1)] >= 1);
                if (f[i])
                    first_meet = i;
            }

            if (first_meet < cnt + m - n + w * k) {
                for (int i = k - 1; i >= 0; --i) {
                    if (first_meet >= cnt + m - n + w * i || i == 0) {
                        cout << d - k - 1 + i << '\n';
                        break;
                    }
                }
                break;
            } else if (d > max_dep) {
                cout << d - 1 << '\n';
                break;
            }

            cnt += w * k;
        }
    }

    return 0;
}