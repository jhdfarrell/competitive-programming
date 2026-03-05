#include <iostream>
#include <algorithm>
#include <cstring>
#include <string>
#include <vector>
#include <map>
#include <unordered_map>
#include <set>
#include <stack>
#include <functional>
#include <queue>
#include <iomanip>
#define rep(i, l, r) for (int i = l; i <= r; ++i)
#define rev(i, r, l) for (int i = r; i >= l; --i)
using namespace std;
typedef long long ll;
typedef pair<int, int> pii;
typedef long double ld;

template <typename T>
inline void umin(T & rtn, const T val) {
    if (val < rtn) rtn = val;
}

constexpr int maxn = 20, maxs = 1 << maxn;

constexpr int maxt = 61;
bool dp[maxt][maxs];
int genC[maxn][maxt];

int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    #endif

    int Test, n;
    scanf("%d%d", &Test, &n);
    const int S = 1 << n, T = n * 3 + 1, lim = (1 << n) - 1;

    auto gc = []() -> char {
        char c = getchar();
        while (c != '0' && c != '1')
            c = getchar();
        return c;
    };
    auto inputBin = [&gc, &n](int &rtn) {
        rtn = 0;
        rep(i, 0, n - 1) {
            rtn = rtn << 1 | gc() - '0';
        }
    };
    function<void(int)> printBin = [&printBin](const int x) {
        if (!x) putchar('0');
        else if (x == 1) putchar('1');
        else printBin(x >> 1), putchar((x & 1) + '0');
    };

    auto genCirc = [&n, &lim](const int st, int ln) {
        if (ln <= n || ln > (n << 1)) {
            if (ln > (n << 1)) ln -= (n << 1);
            return st >= ln - 1 ? (1 << ln) - 1 << (st - ln + 1) : ~((1 << n - ln) - 1 << st + 1) & lim;
        }
        ln -= n;
        return ~(st >= ln - 1 ? (1 << ln) - 1 << (st - ln + 1) : ~((1 << n - ln) - 1 << st + 1) & lim) & lim;
    };

    // while (true) {
    //     int x, v;
    //     scanf("%d%d", &x, &v);
    //     const int val = genCirc(x, v);
    //     printBin(val);
    //     puts("");
    // }

    rep(i, 0, n - 1) rep(j, 0, T - 1) genC[i][j] = genCirc(i, j);
    dp[0][0] = 1;
    for (int i = 1; i < T; ++i)
        for (int j = 0; j < S; ++j)
            for (int k = 0; !dp[i][j] && k < n; ++k)
                // dp[i][j] = dp[i - 1][j ^ genCirc(k, i)];
                dp[i][j] = dp[i - 1][j ^ genC[k][i]];
    // puts("0\n1\n3\n2");

    while (Test--) {
        int lg, sw;
        inputBin(lg), inputBin(sw);
        rep(i, 0, T - 1) {
            if (dp[i][lg]) {
                cout << i << '\n';
                break;
            }
            lg ^= sw;
            if (sw & 1) sw = (sw | 1 << n) >> 1;
            else sw >>= 1;
        }
    }

    return 0;
}