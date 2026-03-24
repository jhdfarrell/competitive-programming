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
// #define int ll
#define mp make_pair
#define pii pair<int, int>
#define fi first
#define se second
#define veci vector<int>

int gen(int l, int r) {
    return rand() % (r - l + 1) + l;
}

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    srand(time(NULL));
    int T = 5;
    cout << T << '\n';
    while (T--) {
        int n, m;
        n = 5, m = 8;
        map<pair<int, int>, bool> edges;
        for (int i = 1, u, v; i <= m; ++i) {
            u = gen(1, n - 1);
            v = gen(u + 1, n);
            if (edges[make_pair(u, v)])
                continue;
            edges[make_pair(u, v)] = true;
        }

        cout << n << ' ' << edges.size() << '\n';
        for (auto& p : edges) {
            cout << p.first.first << ' ' << p.first.second << '\n';
        }
    }

    return 0;
}