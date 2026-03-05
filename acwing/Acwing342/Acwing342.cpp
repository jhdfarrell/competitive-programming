#include <iostream>
#include <cstdio>
#include <vector>
#include <queue>

typedef long long ll;

using namespace std;

constexpr int maxn = 25010, inf = 0x3f3f3f3f;

class UnionSet {
private:
    vector<int> fa;
public:
    UnionSet(int n) {
        fa.resize(n + 1);
        for (int i = 1; i <= n; ++i)
            fa[i] = i;
    }
    int find(int x) {
        return fa[x] == x ? x : find(fa[x]);
    }
    void merge(int a, int b) {
        fa[find(a)] = find(b);
    }
};

int n, m1, m2, s;
vector<pair<int, int>> flight[maxn], route[maxn];

void input() {
    cin >> n >> m1 >> m2 >> s;
    for (int i = 1, a, b, c; i <= m1; ++i)
        cin >> a >> b >> c, route[a].push_back({ b, c }), route[b].push_back({ a, c });
    for (int i = 1, a, b, c; i <= m2; ++i)
        cin >> a >> b >> c, flight[a].push_back({ b, c });
}

void judgeConn(UnionSet &conn, vector<vector<int>> &conn_elem) {
    for (int i = 1; i <= n; ++i)
        for (auto &vw : route[i])
            conn.merge(i, vw.first);
    for (int i = 1; i <= n; ++i)
        conn_elem[conn.find(i)].push_back(i);
}

void topo(UnionSet &conn, vector<vector<int>> &conn_elem) {
    vector<int> in(n + 1, 0), dis(n + 1, inf);
    queue<int> st;
    for (int i = 1; i <= n; ++i)
        for (auto &vw : flight[i])
            ++in[conn.find(vw.first)];
    dis[s] = 0;
    for (int i = 1; i <= n; ++i)
        if (!in[conn.find(i)] && conn.find(i) == i)
            st.push(conn.find(i));
    while (!st.empty()) {
        auto dijkstra = [&](int st_conn) {
            priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> que;
            for (int x : conn_elem[st_conn])
                if (dis[x] < inf)
                    que.push({ dis[x], x });
            while (!que.empty()) {
                const int cost = que.top().first, u = que.top().second; que.pop();
                if (dis[u] != cost) continue;
                for (pair<int, int> vw : route[u]) {
                    if (dis[u] + vw.second < dis[vw.first]) {
                        dis[vw.first] = dis[u] + vw.second;
                        que.push({ dis[u] + vw.second, vw.first });
                    }
                }
            }
            };
        const int beg = st.front(); st.pop();
        dijkstra(beg);
        for (int u : conn_elem[beg]) {
            for (auto &vw : flight[u]) {
                if (dis[u] < inf)
                    dis[vw.first] = min(dis[vw.first], dis[u] + vw.second);
                if (!--in[conn.find(vw.first)])
                    st.push(conn.find(vw.first));
            }
        }
    }
    for (int i = 1; i <= n; ++i) {
        if (dis[i] < inf) cout << dis[i] << '\n';
        else cout << "NO PATH\n";
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    // type in your program here
    input();
    UnionSet conn(n + 1);
    vector<vector<int>> conn_elem(n + 1);
    judgeConn(conn, conn_elem);
    topo(conn, conn_elem);
    return 0;
}