#include <iostream>
#include <vector>
#include <queue>

#ifdef ONLINE_JUDGE
#define TEST
#else
#define TEST
#endif

#ifdef TEST
// #define FIO
#endif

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

constexpr int maxn = 100005;

struct Side {
    int u, v, id;
}sides[maxn];

int n, m, ind_ans2, ans2[maxn];
vector<int> V[maxn];
vector<int> abandoned;

inline void input() {
    int u, v;
    cin >> m >> n;
    for (int i = 1; i <= m; ++i) {
        cin >> u >> v;
        sides[i] = { u,v,i };
        V[u].push_back(i), V[v].push_back(i);
    }
}

bool vis[maxn];

queue<pair<int, int>> que;
int bfs(const int x) {
    pair<int, int> rcd = { 0,0 };
    que.push({ x,0 });
    while (!que.empty()) {
        pair<int, int> tp = que.front(); que.pop();
        vis[tp.first] = true;
        for (int side : V[tp.first]) {
            const int v = tp.first ^ sides[side].u ^ sides[side].v;
            if (vis[v]) {
                if (v != tp.second && sides[side].id) {
                    if (rcd == make_pair(0, 0))
                        rcd = { sides[side].u,side };
                    else abandoned.push_back(side);
                    sides[side].id = 0;
                } else if (sides[side].id) tp.second = 0;
                continue;
            }
            que.push({ v,tp.first }); vis[v] = true;
        }
    }
    if (rcd != make_pair(0, 0)) {
        ans2[++ind_ans2] = rcd.second;
        return rcd.first;
    }
    return x;
}
void dfs(const int x, const int fa) {
    for (int side : V[x]) {
        const int v = x ^ sides[side].u ^ sides[side].v;
        if (!sides[side].id || v == fa) continue;
        ans2[++ind_ans2] = sides[side].id;
        sides[side].id = 0;
        dfs(v, x);
    }
}
inline void solve() {
    for (int i = 1; i <= n; ++i) {
        if (vis[i]) continue;
        dfs(bfs(i), 0);
    }
    cout << abandoned.size() << '\n';
    for (int i = 1; i <= ind_ans2; ++i)
        cout << ans2[i] << '\n';
    for (int i : abandoned)
        cout << i << '\n';
}

int main() {
    #ifdef FIO
    constexpr char *READ_FILE_NAME = ".in";
    constexpr char *WRITE_FILE_NAME = ".out";
    FILE *READ_FILE = freopen(READ_FILE_NAME, "r", stdin);
    FILE *WRITE_FILE = freopen(WRITE_FILE_NAME, "w", stdout);
    #endif
    
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    input();
    solve();

    #ifndef TEST
    while (true);
    #endif

    return 0;
}