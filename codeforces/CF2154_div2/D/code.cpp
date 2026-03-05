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
#define int ll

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

#ifdef ONLINE_JUDGE
constexpr int maxn = 200010;
#else
constexpr int maxn = 110;
#endif

vector<int> V[maxn];

bool mark[maxn];
int dep[maxn];

bool dfs(int u, int fa, int n) {
    if (u == n)
        mark[u] = true;
    dep[u] = dep[fa] + 1;
    for (int v : V[u]) {
        if (v == fa)
            continue;
        mark[u] |= dfs(v, u, n);
    }
    return mark[u];
}

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int T; cin >> T;
    while (T--) {
        int n;
        cin >> n;
        for (int i = 1; i <= n; ++i)
            mark[i] = false,
            dep[i] = 0,
            V[i].clear();
        for (int i = 1; i < n; ++i) {
            int u, v;
            cin >> u >> v;
            V[u].push_back(v);
            V[v].push_back(u);
        }

#ifndef ONLINE_JUDGE
        cout << "next\n";
#endif

        vector<pair<int, int>> answers;

        int dep_cat = 1;
        auto move = [&dep_cat, &answers]() {
            // cout << "1\n";
            answers.push_back(make_pair(1, 0));
            dep_cat ^= 1;
        };
        auto del = [&answers](int x) {
            // cout << 2 << ' ' << x << '\n';
            answers.push_back(make_pair(2, x));
        };

        dfs(1, 0, n);

        vector<int> vec_odd(1, 0), vec_even(1, 0);
        for (int i = 1; i <= n; ++i) {
            if (mark[i])
                continue;
            if (dep[i] & 1) {
                vec_odd.push_back(i);
            } else {
                vec_even.push_back(i);
            }
        }
        sort(vec_odd.begin() + 1, vec_odd.end(), [](int a, int b) { return dep[a] < dep[b]; });
        sort(vec_even.begin() + 1, vec_even.end(), [](int a, int b) { return dep[a] < dep[b]; });

        bool have_not = true;
        while (vec_odd.size() > 1 || vec_even.size() > 1) {
            const int odd_most = dep[vec_odd.back()];
            const int even_most = dep[vec_even.back()];
            if (odd_most >= even_most) {
                if (dep_cat == 1)
                    move();
                del(vec_odd.back());
                move();
                vec_odd.pop_back();
            } else {
                if (dep_cat == 0)
                    move();
                del(vec_even.back());
                move();
                vec_even.pop_back();
            }
            have_not = false;
        }

        for (int i = 1; i < n; ++i)
            if (mark[i]) {
                if (dep[i] & 1)
                    vec_odd.push_back(i);
                else
                    vec_even.push_back(i);
            }
        sort(vec_odd.begin() + 1, vec_odd.end(), [](int a, int b) { return dep[a] > dep[b]; });
        sort(vec_even.begin() + 1, vec_even.end(), [](int a, int b) { return dep[a] > dep[b]; });

        while (vec_odd.size() > 1 || vec_even.size() > 1) {
            const int odd_most = dep[vec_odd.back()];
            const int even_most = dep[vec_even.back()];
            if (odd_most && odd_most <= even_most || !even_most) {
                if (dep_cat == 1)
                    move();
                del(vec_odd.back());
                move();
                vec_odd.pop_back();
            } else {
                if (dep_cat == 0)
                    move();
                del(vec_even.back());
                move();
                vec_even.pop_back();
            }
            have_not = false;
        }

        cout << answers.size() << '\n';
        for (auto p : answers) {
            if (p.first == 1) {
                cout << 1 << '\n';
            } else {
                cout << 2 << ' ' << p.second << '\n';
            }
        }
    }

    return 0;
}