#include <iostream>
#include <algorithm>
#include <set>
#include <vector>
#include <stack>
#include <unordered_map>
#include <iomanip>
#include <cstdlib>
#include <cstring>
#include <string>
#include <map>
#include <cassert>
using namespace std;

#define rep(i, l, r) for (int i = (l); i <= (r); ++i)
#define per(i, r, l) for (int i = (r); i >= (l); --i)
// #define ONLINE_JUDGE

constexpr int maxn = 200010, maxm = 200010;

int n, m;
int a[maxn], c[maxm];
char v[maxm];

int fa[maxn], sz[maxn], color[maxn];

stack<char> stks[maxn];

int find(int x) {
    return fa[x] == x ? x : fa[x] = find(fa[x]);
}

void merge(int x, int y) {
    x = find(x), y = find(y);
    if (x == y)
        return;
    fa[x] = y;
    sz[y] += sz[x];
}

int main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    cin >> n;
    rep(i, 1, n)
        cin >> a[i];
    cin >> m;
    rep(i, 1, m) {
        string tmp;
        cin >> c[i] >> tmp;
        v[i] = tmp[0];
    }

    rep(i, 1, m) {
        stks[c[i]].push(v[i]);
    }

    rep(i, 1, n)
        fa[i] = i;

    rep(i, 1, n) {
        sz[i] = 1;
    }

    rep(i, 1, n) {
        if (stks[i].empty())
            merge(i, a[i]);
        else
            color[i] = stks[i].top();
    }

    vector<int> ans(256, 0);

    rep(i, 1, n) {
        ans[color[find(i)]] += 1;
    }

    struct Ans {
        int c, o, w;
    };
    stack<Ans> anses;

    per(i, m, 1) {
        // cout << ans['C'] << ' ' << ans['O'] << ' ' << ans['W'] << '\n';
        anses.push({ ans['C'], ans['O'], ans['W'] });

        const int cur_c = c[i], cur_sz = sz[c[i]];
        ans[stks[cur_c].top()] -= cur_sz;
        stks[cur_c].pop();
        if (stks[cur_c].empty()) {
            merge(cur_c, a[cur_c]);
            if (!stks[find(a[cur_c])].empty())
                ans[stks[find(a[cur_c])].top()] += cur_sz;
        } else {
            ans[stks[cur_c].top()] += cur_sz;
        }
    }

    while (!anses.empty()) {
        const int c = anses.top().c, o = anses.top().o, w = anses.top().w;
        cout << c << ' ' << o << ' ' << w << '\n';
        anses.pop();
    }

    return 0;
}



