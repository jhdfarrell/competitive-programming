#include <iostream>
#include <vector>

#ifdef ONLINE_JUDGE
#define TEST
#else
#define TEST
#endif

#ifdef TEST
#define FIO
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

constexpr int maxn = 2510;

int n, clockes[maxn];
vector<int> V[maxn];

constexpr int mod12(const int x) {
    return (x % 12 + 12) % 12;
}

inline void input() {
    int a, b;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> clockes[i];
    for (int i = 1; i < n; ++i) {
        cin >> a >> b;
        V[a].push_back(b);
        V[b].push_back(a);
    }
}

int dp[maxn];
inline void dfsDp(const int x, const int fa = 0) {
    dp[x] = mod12(clockes[x]);
    for (int v : V[x]) {
        if (v != fa) {
            dfsDp(v, x);
            dp[x] = mod12(dp[x] + mod12(-dp[v]));
        }
    }
}
inline void solveDp() {
    int ans = 0;
    for (int i = 1; i <= n; ++i) {
        dfsDp(i);
        ans += (!dp[i] || dp[i] == 1);
    }
    cout << ans;
}

int n_col[2], sum_by_col[2];
inline void dfsLinear(const int x, const int col = 0, const int fa = 0) {
    sum_by_col[col] = mod12(sum_by_col[col] + clockes[x]);
    ++n_col[col];
    for (int v : V[x])
        if (v != fa)
            dfsLinear(v, !col, x);
}
inline void solveLinear() {
    dfsLinear(1);
    if (sum_by_col[0] == mod12(sum_by_col[1] + 1))
        cout << n_col[0];
    else if (sum_by_col[0] == mod12(sum_by_col[1] - 1))
        cout << n_col[1];
    else if (sum_by_col[0] == sum_by_col[1])
        cout << n;
    else cout << 0;
}

int main() {
    #ifdef FIO
    constexpr char *READ_FILE_NAME = "clocktree.in";
    constexpr char *WRITE_FILE_NAME = "clocktree.out";
    FILE *READ_FILE = freopen(READ_FILE_NAME, "r", stdin);
    FILE *WRITE_FILE = freopen(WRITE_FILE_NAME, "w", stdout);
    #endif

    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    input();
    // solveDp();
    solveLinear();

    #ifndef TEST
    while (true);
    #endif

    return 0;
}