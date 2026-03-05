#include <iostream>
#include <algorithm>
#include <cstring>
#include <utility>
using namespace std;

constexpr int maxn = 50010, maxb = 450, mod = 1000000007;
// constexpr int maxn = 5010, maxb = 51, mod = 1000000007;
constexpr int mmod(const int x) {
    return x < mod ? x : x - mod < mod ? x - mod : x % mod;
}
inline void mplus(int &x, const int d) {
    x = mmod(x + d);
}

int dp_n[maxb][maxn], dp_m[maxb][maxn];

struct TreeArray {
    int arr[maxn] = {};
    inline void add(int x, const int d) {
        ++x;
        for (; x < maxn; x += (x & -x))
            mplus(arr[x], d);
    }
    inline int query(int x) {
        ++x;
        int sum = 0;
        for (; x; x -= (x & -x))
            mplus(sum, arr[x]);
        return sum;
    }
} tree1, tree2;
int sumn[maxn], summ[maxn];

struct Node {
    int ord, fst, scd;
    constexpr bool operator<(const Node &oth) const {
        return fst < oth.fst;
}
} tn[maxn], tm[maxn];

int ans[maxn];

int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    #endif

    int T; cin >> T;
    for (int t = 1, n, m; t <= T; ++t)
        cin >> n >> m, tn[t] = { t, n, m }, tm[t] = { t, m, n };
    sort(tn + 1, tn + T + 1);
    sort(tm + 1, tm + T + 1);

    dp_n[1][0] = dp_m[1][0] = 1;
    for (int i = 1; i < maxb; ++i) {
        for (int j = 0; j < maxn; ++j) {
            const int sumb = (i * (i - 1) >> 1) - j;
            if (sumb < 0 || sumb >= maxn) continue;
            if (!(i == 1 && !j))
                dp_n[i][j] = sumn[j], dp_m[i][j] = summ[j];
        }
        for (int j = 0; j < maxn; ++j) {
            const int sumb = (i * (i - 1) >> 1) - j;
            if (sumb < 0 || sumb >= maxn) continue;
            mplus(sumn[sumb], dp_m[i][j]), mplus(summ[sumb], dp_n[i][j]);
        }
    }

    for (int j = 0, k = 1, p = 1; j < maxn; ++j) {
        for (int i = 1; i < maxb; ++i) {
            int sum_n = j, sum_m = (i * (i - 1) >> 1) - j;
            if (sum_m < 0) continue;
            tree1.add(sum_m, dp_n[i][j]);
            sum_n = (i * (i - 1) >> 1) - j, sum_m = j;
            tree2.add(sum_n, dp_m[i][j]);
        }
        while (k <= T && tn[k].fst == j)
            mplus(ans[tn[k].ord], tree1.query(tn[k].scd)), ++k;
        while (p <= T && tm[p].fst == j)
            mplus(ans[tm[p].ord], tree2.query(tm[p].scd)), ++p;
    }

    for (int t = 1; t <= T; ++t)
        cout << ((ans[t] - 2) % mod + mod) % mod << '\n';

    return 0;
}