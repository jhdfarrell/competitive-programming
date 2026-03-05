// #include <bits/stdc++.h>
#include <iostream>
#include <algorithm>
#include <cstring>
#include <string>
#include <cstdlib>
#include <cassert>
#include <set>
#include <queue>
#include <stack>
#include <map>
#include <unordered_map>
#include <functional>
#include <vector>
using namespace std;
typedef long long ll;

constexpr int inf_int = 0x3f3f3f3f;
constexpr ll inf_ll = 0x3f3f3f3f3f3f3f3fLL;

#define fi first
#define se second
#define rep(i, l, r) for (int i = (l); i <= (r); ++i)
#define per(i, r, l) for (int i = (r); i >= (l); --i)

constexpr int maxn = 200010 * 2, maxm = 200010 * 2;

int n, m;

struct Edge {
    int u, v, w, nxt;
} edges[maxm * 2];
int cnt_edge = 1, head[maxn];
void clear_map() {
    cnt_edge = 1;
    rep(i, 1, n)
        head[i] = 0;
}
inline void add(int u, int v, int w) {
    edges[++cnt_edge] = { u, v, w, head[u] };
    head[u] = cnt_edge;
}

struct RString {
    vector<pair<int, int>> abbr;

    inline bool operator>(const RString& oth) const {
        int sz_this = 0, sz_oth = 0;
        for (int i = 0; i < min(abbr.size(), oth.abbr.size()); ++i) {
            if (abbr[i].fi < oth.abbr[i].fi)
                return false;
            else if (abbr[i].fi > oth.abbr[i].fi)
                return true;

            if (abbr[i].se > oth.abbr[i].se && i + 1 < oth.abbr.size()) {
                if (oth.abbr[i + 1].fi > abbr[i].fi)
                    return false;
                else if (oth.abbr[i + 1].fi < abbr[i].fi)
                    return true;
                else
                    assert(false);
            } else if (abbr[i].se < oth.abbr[i].se && i + 1 < abbr.size()) {
                if (abbr[i + 1].fi < abbr[i].fi)
                    return false;
                else if (abbr[i + 1].fi > abbr[i].fi)
                    return true;
                else
                    assert(false);
            }
        }

        for (int i = 0; i < abbr.size(); ++i)
            sz_this += abbr[i].se;
        for (int i = 0; i < oth.abbr.size(); ++i)
            sz_oth += oth.abbr[i].se;

        return sz_this > sz_oth;
    }

    RString(vector<pair<int, int>> abbr) : abbr(abbr) {

    }

    RString(string s) {
        abbr.clear();
        abbr.emplace_back(1, 0);
        for (int i = 0; i < s.length(); ++i) {
            const char c = s[i];
            if (c == abbr.back().fi)
                abbr.back().se += 1;
            else
                abbr.emplace_back(c - 'a' + 1, 1);
        }
    }

    static RString combine(const RString& a, const int w) {
        vector<pair<int, int>> abbr = a.abbr;
        if (w == abbr.back().fi)
            abbr.back().se += 1;
        else
            abbr.emplace_back(w, 1);
        return RString(abbr);
    }

    static RString inf_extend(const RString& a, const int w) {
        vector<pair<int, int>> abbr = a.abbr;
        if (w == abbr.back().fi)
            abbr.back().se = inf_int;
        else
            abbr.emplace_back(w, inf_int);
        return RString(abbr);
    }
};

int main() {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);

    // while (true) {
    //     string a, b;
    //     cin >> a >> b;
    //     const RString A(a), B(b);
    //     cout << (A > B ? ">" : (B > A ? "<" : "=")) << '\n';
    // }

    int T;
    cin >> T;
    while (T--) {
        cin >> n >> m;
        clear_map();
        rep(i, 1, m) {
            int u, v, w;
            string s;
            cin >> u >> v >> s;
            w = s[0] - 'a' + 1;
            add(u, v, w);
            add(v, u, w);
        }

        if (n == 1 && m == 0) {
            cout << "0\n";
            continue;
        }

        vector<int> dis(n + 1, -1);
        struct QNode {
            int node, dist;
            RString rstr;
            QNode(int node, int dist, RString rstr) : node(node), dist(dist), rstr(rstr) {
                // 
            }
            bool operator<(const QNode& oth) const {
                return rstr > oth.rstr;
            }
        };
        priority_queue<QNode> heap;
        heap.emplace(1, 0, RString(vector<pair<int, int>>(1, make_pair(0, 1))));
        while (!heap.empty()) {
            const QNode unode = heap.top();
            heap.pop();
            const int u = unode.node, dist = unode.dist;

            if (dis[u] != -1)
                continue;
            dis[u] = dist;

            int min_vw = inf_int;
            for (int vw = head[u]; vw; vw = edges[vw].nxt) {
                const int v = edges[vw].v, w = edges[vw].w;
                min_vw = min(min_vw, w);
            }

            for (int vw = head[u]; vw; vw = edges[vw].nxt) {
                const int v = edges[vw].v, w = edges[vw].w;
                if (dis[v] != -1)
                    continue;

                if (w == min_vw)
                    heap.emplace(v, dist + 1, RString::combine(unode.rstr, min_vw));
                else
                    heap.emplace(v, -inf_int, RString::inf_extend(unode.rstr, min_vw));
            }
        }

        rep(i, 1, n - 1) {
            cout << max(dis[i], -1) << ' ';
        }
        cout << max(dis[n], -1) << '\n';
    }

    return 0;
}

// 5 5
// 1 2 d
// 1 3 d
// 2 4 c
// 3 5 b
// 5 4 a

// 1
// 7 8
// 6 7 y
// 7 4 x
// 1 2 z
// 1 3 z
// 2 4 z
// 2 5 x
// 3 6 x
// 5 4 x

// 1
// 7 8
// 6 7 x
// 7 4 x
// 1 2 z
// 1 3 z
// 2 4 z
// 2 5 y
// 3 6 x
// 5 4 x


