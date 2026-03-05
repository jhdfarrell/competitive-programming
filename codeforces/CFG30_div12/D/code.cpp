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
#define rep(i, l, r) for (int (i) = (l); (i) <= (r); ++(i))
#define per(i, r, l) for (int (i) = (r); (i) >= (l); --(i))

constexpr int mod = 1000000007;
inline int mmod(const int x) { return x < mod ? x >= 0 ? x : x + mod >= 0 ? x + mod : (x % mod + mod) % mod : x - mod < mod ? x - mod : x % mod; }
inline ll mmod(const ll x) { return x < mod ? x >= 0 ? x : x + mod >= 0 ? x + mod : (x % mod + mod) % mod : x - mod < mod ? x - mod : x % mod; }

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int T; cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        string s, t;
        cin >> s >> t;
        s = " " + s, t = " " + t;

        if (s == t) {
            cout << "0\n";
            continue;
        }

        vector<int> vertices_of_t(1, 0);
        vertices_of_t.push_back(1);
        rep(i, 2, n)
            if (t[i] != t[i - 1])
                vertices_of_t.push_back(i);
        const int k = vertices_of_t.size() - 1;

        int step;
        string cur = s;
        vector<string> ans;
        for (step = 1; step <= m; ++step) {
            // cerr << cur << '\n';

            vector<int> lefts;
            bool imposs = false;
            for (int pos = n, cur_vert = k; cur_vert >= 1; --cur_vert) {
                pos = min(pos, vertices_of_t[cur_vert]);
                while (pos >= 1 && cur[pos] != t[vertices_of_t[cur_vert]])
                    --pos;
                if (pos == 0) {
                    imposs = true;
                    break;
                }
                lefts.push_back(pos);
            }
            if (imposs) {
                step = m + 1;
                continue;
            }

            vector<int> suck_left(n + 1, 0);
            for (int i = 0; i < lefts.size(); ++i) {
                const int l = lefts[i], r = (i == 0 ? n : lefts[i - 1] - 1);
                if (l != vertices_of_t[k - i])
                    suck_left[l] = 1;
                for (int pos = l + 1; pos <= r; ++pos) {
                    if (cur[pos - 1] == t[vertices_of_t[k - i]])
                        suck_left[pos] = 1;
                }
            }

            per(i, n, 2)
                if (suck_left[i])
                    cur[i] = cur[i - 1];

            ans.push_back(cur);

            if (cur == t)
                break;
        }

        if (step > m) {
            cout << "-1\n";
            continue;
        } else {
            cout << ans.size() << '\n';
            for (const string& str : ans)
                cout << str.substr(1) << '\n';
        }
    }

    return 0;
}