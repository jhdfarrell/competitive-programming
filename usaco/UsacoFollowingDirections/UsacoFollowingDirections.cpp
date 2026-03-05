#include <iostream>

#ifdef ONLINE_JUDGE
#define TEST
#else
#define TEST
#endif

typedef long long ll;

using namespace std;

constexpr int maxn = 1505;

bool mp[maxn][maxn];
int n, costR[maxn], costD[maxn];

int from[maxn][maxn];

inline void input() {
    char c;
    cin >> n;
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j)
            cin >> c, mp[i][j] = (c == 'D');
        cin >> costR[i];
    }
    for (int i = 1; i <= n; ++i)
        cin >> costD[i];
}

inline void calcFrom() {
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            from[i][j] = (mp[i - 1][j] ? from[i - 1][j] : 0) + (!mp[i][j - 1] ? from[i][j - 1] : 0) + 1;
}

inline void queries() {
    int ans = 0;
    for (int i = 1; i <= n; ++i)
        ans += (!mp[i][n] ? costR[i] * from[i][n] : 0) + (mp[n][i] ? costD[i] * from[n][i] : 0);
    cout << ans << '\n';

    int Q, x, y, i, j;
    cin >> Q;
    while (Q--) {
        cin >> x >> y;
        
        i = x, j = y;
        while (i <= n && j <= n)
            (mp[i][j] ? ++i : ++j), from[i][j] -= from[x][y];
        ans -= from[x][y] * (i > n ? costD[j] : costR[i]);
        
        mp[x][y] = !mp[x][y];
        i = x, j = y;
        while (i <= n && j <= n)
            (mp[i][j] ? ++i : ++j), from[i][j] += from[x][y];
        ans += from[x][y] * (i > n ? costD[j] : costR[i]);

        cout << ans << '\n';
    }
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif
    
    // type in your program here
    input(); calcFrom(); queries();

    #ifndef TEST
    while (true);
    #endif

    return 0;
}