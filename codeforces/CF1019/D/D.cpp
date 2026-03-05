// #include <bits/stdc++.h>
#include <iostream>
#include <algorithm>
#include <cstdio>
#include <functional>
#include <algorithm>
// #include <iomanip>
// #include <cstdlib>
#include <list>
// #include <ctime>
#include <set>
#include <unordered_map>
#include <map>
#include <queue>
#include <cassert>
#include <cstring>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef long double ld;
#define rep(i, l, r) for (int i = (l); i <= (r); ++i)
#define per(i, r, l) for (int i = (r); i >= (l); --i)

constexpr int maxn = 200010, maxm = 20000010;

struct Map {
    struct Node {
        int u, v, nxt;
    } edges[maxm];
    int cnt_edge = 1, head[maxn];
    void clear(int n) {
        cnt_edge = 1;
        memset(head + 1, 0, sizeof(int) * n);
    }
    void add(int u, int v) {
        edges[++cnt_edge] = { u, v, head[u] };
        head[u] = cnt_edge;
    }
} mp;

int main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
#endif

    int T; cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<int> a(n + 1, 0);
        rep(i, 1, n)
            cin >> a[i];

        list<pair<int, int>> lst;
        rep(i, 1, n)
            lst.push_back(make_pair(i, a[i]));

        int round = 1;
        while (lst.size() > 1) {
            auto connect = [n, a, round](int u, int v) {
                if (round & 1) {
                    mp.add(u, v);
                } else mp.add(v, u);
            };

            bool rising = true;
            for (auto it = lst.begin(); it != lst.end(); ) {
                if (it->second > round || it->second == -1) {
                    if (it != lst.begin()) {
                        auto lst = --it;
                        ++it;
                        connect(it->first, lst->first);
                    }
                    if (it != --lst.end()) {
                        auto nxt = ++it;
                        --it;
                        connect(it->first, nxt->first);
                    }
                } else if (it == lst.begin()) {
                    auto nxt = ++it;
                    --it;
                    connect(nxt->first, it->first);
                    rising = false;
                } else if (it != --lst.end()) {
                    auto nxt = ++it;
                    --it;
                    if (rising) {
                        connect(it->first, nxt->first);
                    } else {
                        connect(nxt->first, it->first);
                    }
                }
                if (it->second == round) {
                    rising = true;
                    auto tmp = ++it;
                    lst.erase(--it);
                    it = tmp;
                } else ++it;
            }

            ++round;
        }

        vector<int> deg(n + 1, 0);
        queue<int> begins;
        rep(i, 1, mp.cnt_edge) {
            ++deg[mp.edges[i].v];
        }
        rep(i, 1, n) {
            if (deg[i] == 0) {
                begins.push(i);
            }
        }
        int idx = 0;
        vector<int> ans(n + 1, 0);
        while (!begins.empty()) {
            const int u = begins.front();
            begins.pop();
            ans[u] = ++idx;
            for (int vw = mp.head[u]; vw; vw = mp.edges[vw].nxt) {
                const int v = mp.edges[vw].v;
                if (!--deg[v]) {
                    begins.push(v);
                }
            }
        }

        mp.clear(n);

        rep(i, 1, n) {
            cout << ans[i] << ' ';
        }
        cout << '\n';
    }

    return 0;
}
