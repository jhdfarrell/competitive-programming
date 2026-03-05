#include <iostream>
#include <algorithm>
#include <cstring>
#include <string>
#include <vector>
#include <map>
#include <unordered_map>
#include <set>
#include <iomanip>
#include <functional>
#define rep(i, l, r) for (int i = l; i <= r; ++i)
using namespace std;
typedef long long ll;

int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    #endif

    int n; cin >> n;
    vector<int> h(n + 1, 0);
    rep(i, 1, n) cin >> h[i];

    int q; cin >> q;
    struct Query { int x, y, out = 0; };
    vector<Query> queries(q + 1);
    rep(i, 1, q) cin >> queries[i].x >> queries[i].y;

    auto solve = [&n, &q, &h, &queries](function<bool(int, int, int)> gLower) {
        int ans = 0;
        vector<set<int>> sts(n + 1);
        auto constructSet = [&n, &ans, &h, &sts, &gLower](const int lft) {
            ans -= sts[lft].size();
            sts[lft].clear();
            rep(i, lft + 1, n) {
                if (!sts[lft].empty() && gLower(lft, i, *--sts[lft].end()))
                    continue;
                sts[lft].insert(i);
                ++ans;
            }
        };
        auto editVal = [&n, &ans, &h, &sts, &gLower](const int lft, const int nw_val) {
            if (sts[lft].find(nw_val) != sts[lft].end()) {
                sts[lft].erase(sts[lft].find(nw_val));
                --ans;
            }
            auto it_lst = sts[lft].lower_bound(nw_val);
            auto it_nxt = sts[lft].upper_bound(nw_val);
            if (!sts[lft].empty()) --it_lst;
            if (!sts[lft].empty() && *sts[lft].begin() < nw_val && gLower(lft, nw_val, *it_lst))
                return false;
            while (it_nxt != sts[lft].end() && gLower(lft, *it_nxt, nw_val))
                --ans, sts[lft].erase(it_nxt++);
            ++ans, sts[lft].insert(nw_val);
            return true;
        };

        rep(i, 1, n)
            constructSet(i);

        rep(i, 1, q) {
            const int x = queries[i].x;
            const int y = queries[i].y;
            h[x] += y;
            constructSet(x);
            rep(i, 1, x - 1)
                editVal(i, x);
            queries[i].out += ans;
        }
    };

    solve(
        [&h](const int lft, const int a, const int b) {
        return (ll)(h[a] - h[lft]) * (b - lft) < (ll)(h[b] - h[lft]) * (a - lft);
        }
    );
    rep(i, 1, q)
        cout << queries[i].out << '\n';

    return 0;
}