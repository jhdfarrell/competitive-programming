#include <iostream>
#include <vector>

#ifdef ONLINE_JUDGE
#define TEST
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

constexpr int maxn = 50005;
constexpr int mlg = 64;

ll d[mlg];
inline void add(ll x) {
    for (int i = mlg - 1; ~i; --i)
        if (x & (1LL << i))
            if (d[i]) x ^= d[i];
            else {
                d[i] = x;
                break;
            }
}

int n, m;
vector<pair<int, ll>> V[maxn];

inline void input() {
    int s, t; ll d;
    cin >> n >> m;
    while (m--) {
        cin >> s >> t >> d;
        V[s].push_back({ t,d });
    }
}

bool vis[maxn];
ll path[maxn];
inline void dfs(const int x) {
    vis[x] = true;
    for (auto v : V[x]) {
        if (!vis[v.first]) {
            path[v.first] = path[x] ^ v.second;
            dfs(v.first);
        } else add(path[x] ^ path[v.first] ^ v.second);
    }
}

inline void findMax() {
    ll ans = path[n];
    for (int i = mlg - 1; ~i; --i)
        if (!(ans & (1LL << i)))
            ans ^= d[i];
    cout << ans << '\n';
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    input();
    dfs(1);
    findMax();

    #ifndef TEST
    while (true);
    #endif

    return 0;
}