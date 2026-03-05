#include <iostream>
#include <queue>

// #define TEST

#ifndef TEST
#define DEBUG
#endif

typedef long long ll;

using namespace std;

#ifdef DEBUG
constexpr bool debug = true;
#else
constexpr bool debug = false;
#endif

constexpr int maxn = 300010;

int fa[maxn];

int find(const int x) {
    if (fa[x] == x) return x;
    return fa[x] = find(fa[x]);
}
inline void merge(const int x, const int y) {
    if (debug)cout << x << ' ' << y << " merged\n";
    fa[find(y)] = find(fa[x]);
}

struct QNode {
    ll itime, farmer, tcost;
    constexpr bool operator<(const QNode &oth) const {
        return tcost + itime > oth.tcost + oth.itime;
    }
};

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    int n, m;
    ll inp;
    priority_queue<QNode> que;
    queue<ll> free;

    cin >> n >> m;
    for (int i = 1; i <= m; ++i) {
        cin >> inp;
        que.push({ 0, i, inp });
    }

    for (int i = 1; i <= m; ++i)
        fa[i] = i;

    ll t;
    for (int i = m + 1; i <= n + 1; ++i) {
        if (!free.empty()) {
            if (i == n + 1) {
                cout << t << '\n';
                for (int i = 1; i <= m; ++i)
                    cout << (find(i) == find(free.front()));
                break;
            } else {
                cin >> inp;
                que.push({ t,free.front(),inp });
                free.pop();
                continue;
            }
        }

        const QNode fst_farmer = que.top();
        t = fst_farmer.itime + fst_farmer.tcost;

        if (debug) cout << fst_farmer.farmer << ',' << fst_farmer.itime << ',' << fst_farmer.tcost << ' ' << t << '\n';

        if (!free.empty()) merge(fst_farmer.farmer, free.front());
        do {
            merge(fst_farmer.farmer, que.top().farmer);
            free.push(que.top().farmer);
            if (free.size()&&find(que.top().farmer) != find(free.back()));
            que.pop();
        } while (!que.empty() && que.top().itime + que.top().tcost == t);
        
        if (i <= n) {
            cin >> inp;
            que.push({ t, free.front(), inp });
            free.pop();
        } else {
            cout << t << '\n';
            for (int i = 1; i <= m; ++i)
                cout << (find(i) == find(fst_farmer.farmer));
        }
    }
    
    #ifndef TEST
    while (true);
    #endif

    return 0;
}