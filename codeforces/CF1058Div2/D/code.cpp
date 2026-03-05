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

        auto query = [&n](const vector<int>& vec) {
            cout << "? " << vec.size() << ' ';
            for (int val : vec)
                cout << val << ' ';
            cout << endl;
            int rtn;
            cin >> rtn;
            return rtn;
        };

        vector<int> a(n * 2 + 1, 0);

        vector<int> once, twice;
        once.reserve(n * 2);
        twice.reserve(n * 2);
        for (int i = 1; i <= n * 2; ++i) {
            once.push_back(i);
            const int rtn = query(once);
            if (rtn != 0) {
                once.pop_back();
                twice.push_back(i);
                a[i] = rtn;
            } else {

            }
        }

        for (int i = 1; i <= n * 2; ++i) {
            if (a[i] == 0) {
                twice.push_back(i);
                const int rtn = query(twice);
                a[i] = rtn;
                twice.pop_back();
            }
        }

        cout << "! ";
        for (int i = 1; i <= n * 2; ++i)
            cout << a[i] << ' ';
        cout << endl;
    }

    return 0;
}