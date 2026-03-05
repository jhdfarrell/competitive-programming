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
        int n;
        cin >> n;

        auto ask = [](const vector<int>& s, const int x) {
            cout << "? " << x << ' ' << s.size() << ' ';
            for (int y : s)
                cout << y << ' ';
            cout << endl;
            int rtn;
            cin >> rtn;
            return rtn;
        };

        auto answer = [](const vector<int>& path) {
            cout << "! " << path.size() << ' ';
            for (int y : path)
                cout << y << ' ';
            cout << endl;
        };

        vector<int> ans(n + 1, 0);

        vector<int> full_set;
        for (int i = 1; i <= n; ++i)
            full_set.push_back(i);

        vector<int> first_round_res(n + 1, 0);
        vector<vector<int>> by_res(n + 1, vector<int>());
        int mx_first_round = 0;
        for (int i = 1; i <= n; ++i) {
            first_round_res[i] = ask(full_set, i);
            mx_first_round = max(mx_first_round, first_round_res[i]);
            by_res[first_round_res[i]].push_back(i);
        }

        vector<int> s;
        for (int ln = mx_first_round; ln >= 1; --ln) {
            for (int i : by_res[ln]) {
                vector<int> t = s;
                t.push_back(i);

                const int rtn = ask(t, t.front());
                if (rtn == mx_first_round - ln + 1) {
                    s.push_back(i);
                    break;
                }
            }
        }

        answer(s);
    }

    return 0;
}