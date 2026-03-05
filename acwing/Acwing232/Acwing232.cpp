#include <iostream>
#include <iomanip>
#include <cstdlib>

// #ifndef ONLINE_JUDGE
// #define ONLINE_JUDGE
// #endif

#ifdef ONLINE_JUDGE
#define TEST
#endif
#ifndef TEST
#define DEBUG
#endif

typedef long long ll;
typedef long double ldouble;

using namespace std;

#ifdef DEBUG
constexpr bool debug = true;
#else
constexpr bool debug = false;
#endif

constexpr int maxn = 200, maxa = 1000, ext = 10;

int n, l, k, n1, n2, map_size;
ldouble tmp[maxn + ext], dp1[maxn][maxa * maxn], dp2[maxn][maxa * maxn];
struct Node { int size; ldouble poss; } maps[maxn + ext], bags[maxn + ext];

void input() {
    cin >> n >> l >> k;
    for (int i = 1; i <= n; ++i)
        cin >> tmp[i];
    map_size = 0;
    for (int i = 1, inp; i <= n; ++i) {
        cin >> inp;
        if (!~inp) maps[++n1] = { 1, tmp[i] / 100.0 };
        else bags[++n2] = { inp, tmp[i] / 100.0 }, map_size += inp;
    }    
}

void calcDp(const int m, const int sz, const Node *nodes, ldouble dp[][maxa * maxn]) {
    dp[0][0] = 1.0;
    for (int i = 1; i <= m; ++i) {
        for (int k = m; ~k; --k) {
            for (int j = sz; ~j; --j) {
                ldouble tmp = dp[k][j] * (1.0 - nodes[i].poss);
                if (j >= nodes[i].size && k)
                    tmp += dp[k - 1][j - nodes[i].size] * nodes[i].poss;
                dp[k][j] = tmp;
            }
        }
    }
}

ldouble sumUp() {
    for (int k = 0; k <= n2; ++k)
        for (int i = map_size; i; --i)
            dp2[k][i - 1] += dp2[k][i];
    for (int k = n2; k; --k)
        for (int i = 0; i <= map_size; ++i)
            dp2[k - 1][i] += dp2[k][i];

    ldouble rtn = 0.0;
    for (int i = 0; i <= n1; ++i) {
        const int sz_bag = max(i - k, 0), n_suc2 = max(l - i, 0);
        rtn += dp1[i][i] * dp2[n_suc2][sz_bag];
        if (debug) cout << i << ',' << n_suc2 << ',' << sz_bag << ' ' << dp1[i][i] << '*' << dp2[n_suc2][sz_bag] << '=' << dp1[i][i] * dp2[n_suc2][sz_bag] << '\n';
    }
    return rtn;
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    input(); calcDp(n1, n1, maps, dp1), calcDp(n2, map_size, bags, dp2); cout << fixed << setprecision(6) << sumUp();
    
    #ifndef TEST
    while (true);
    #endif

    return 0;
}