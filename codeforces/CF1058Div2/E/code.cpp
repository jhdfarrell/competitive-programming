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
        vector<vector<int>> mp(n + 1, vector<int>(m + 1, 0));
        for (int i = 1; i <= n; ++i) {
            string str;
            cin >> str;
            for (int j = 1; j <= m; ++j) {
                const char c = str[j - 1];
                mp[i][j] = (c == '1');
            }
        }

        constexpr int inf = 0x3fffffff;
        vector<vector<int>> ans(n + 1, vector<int>(m + 1, inf));

        bool reversed = (n > m);
        auto reverse = [&n, &m, &mp, &ans]() {
            vector<vector<int>> mp_rev(m + 1, vector<int>(n + 1, 0));
            vector<vector<int>> ans_rev(m + 1, vector<int>(n + 1, 0));
            for (int i = 1; i <= n; ++i)
                for (int j = 1; j <= m; ++j)
                    mp_rev[j][i] = mp[i][j],
                    ans_rev[j][i] = ans[i][j];
            mp = mp_rev, ans = ans_rev;
            swap(n, m);
        };
        if (reversed)
            reverse();

        for (int t = 1; t <= n; ++t) {
            vector<vector<int>> down(n + 1, vector<int>(m + 1, inf));
            for (int b = t + 1; b <= n; ++b) {
                int nxt = inf;
                for (int col = m; col >= 1; --col) {
                    if (mp[t][col] && mp[b][col])
                        down[b][col] = min(down[b][col], nxt),
                        nxt = col;
                }
            }

            vector<vector<int>> upd(n + 1, vector<int>(m + 1, inf));
            for (int b = t + 1; b <= n; ++b) {
                for (int col = 1; col <= m; ++col) {
                    if (down[b][col] < inf) {
                        for (int k = col; k <= down[b][col]; ++k) {
                            upd[b][k] = min(upd[b][k], (b - t + 1) * (down[b][col] - col + 1));
                        }
                    }
                }
            }

            for (int col = 1; col <= m; ++col) {
                deque<pair<int, int>> que;
                for (int b = t + 1; b <= n; ++b) {
                    const int cur = upd[b][col];
                    while (!que.empty() && que.back().second >= cur)
                        que.pop_back();
                    que.push_back(make_pair(b, cur));
                }

                int lst_b = t - 1;
                while (!que.empty()) {
                    const int nxt_b = que.front().first, val = que.front().second;
                    que.pop_front();

                    while (lst_b + 1 <= nxt_b) {
                        ++lst_b;
                        ans[lst_b][col] = min(ans[lst_b][col], val);
                    }
                }
            }
        }

        if (reversed)
            reverse();
        for (int i = 1; i <= n; ++i) {
            for (int j = 1; j <= m; ++j) {
                cout << (ans[i][j] == inf ? 0 : ans[i][j]) << ' ';
            }
            cout << '\n';
        }
    }

    return 0;
}