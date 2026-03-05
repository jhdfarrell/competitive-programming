#pragma GCC optimize(2)
#include <iostream>
#include <cstdio>
#include <queue>
#include <cstring>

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

using namespace std;

#ifdef DEBUG
constexpr bool debug = true;
#else
constexpr bool debug = false;
#endif

constexpr int maxn = 2000, maxk = 25, maxx = 10000, offset = 10010, ext = 5;

int n, m, arr[maxn + ext], dp[maxn + ext][maxk + ext];
// int sum_val[maxn + ext][maxx + offset + ext], sum_num[maxn + ext][maxx + offset + ext];

struct TreeArr {
    int arr[maxx + offset + ext];
    constexpr int lowbit(int x) { return x & -x; }
    inline void clear() {
        memset(arr, 0, sizeof(arr));
    }
    inline void add(int x, int d) {
        for (; x <= maxx + offset; x += lowbit(x))
            arr[x] += d;
    }
    inline int query(int x) {
        int rtn = 0;
        for (; x; x -= lowbit(x))
            rtn += arr[x];
        return rtn;
    }
} tree_val, tree_num;

int sum_val[maxx + offset + ext], sum_num[maxx + offset + ext];

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    int T = 0;
    while (true) {
        // if (++T > 5) break;
        cin >> n >> m;
        if (!n && !m) break;
        for (int i = 1; i <= n; ++i)
            cin >> arr[i], arr[i] += offset;
        memset(dp, 0x3f, sizeof(dp));
        dp[0][0] = 0;
        int mx = 0;
        for (int i = 1; i <= n; ++i) {
            mx = max(mx, arr[i]);
            // memcpy(sum_val[i], sum_val[i - 1], sizeof(sum_val[i]));
            // memcpy(sum_num[i], sum_num[i - 1], sizeof(sum_num[i]));
            // for (int j = arr[i]; j <= maxx + offset; ++j)
            //     sum_val[i][j] += arr[i],
            //     sum_num[i][j] += 1;
            // tree_val.clear(), tree_num.clear();
            for (int j = 1; j <= i; ++j)
                tree_val.add(arr[j], arr[j]), tree_num.add(arr[j], 1);
            for (int j = 1; j <= i; ++j)
                sum_val[arr[j]] = tree_val.query(arr[j]), sum_num[arr[j]] = tree_num.query(arr[j]);
            priority_queue<int, vector<int>, greater<int>> rpile;
            priority_queue<int> lpile;
            for (int j = i; ~j; --j) {
                if (j < i) {
                    const int B = lpile.top();
                    // const int SLB = (sum_val[i][maxx + offset] - sum_val[i][B]) - (sum_val[j][maxx + offset] - sum_val[j][B]);
                    // const int NLB = (sum_num[i][maxx + offset] - sum_num[i][B]) - (sum_num[j][maxx + offset] - sum_num[j][B]);
                    // const int SSB = (sum_val[i][B]) - (sum_val[j][B]);
                    // const int NSB = (sum_num[i][B]) - (sum_num[j][B]);
                    const int SLB = sum_val[mx] - sum_val[B] - tree_val.query(mx) + tree_val.query(B);
                    const int NLB = sum_num[mx] - sum_num[B] - tree_num.query(mx) + tree_num.query(B);
                    const int SSB = sum_val[B] - tree_val.query(B);
                    const int NSB = sum_num[B] - tree_num.query(B);
                    for (int k = 0; k < m; ++k)
                        dp[i][k + 1] = min(dp[i][k + 1], dp[j][k] + SLB - NLB * B + NSB * B - SSB);
                }
                if (j) {
                    tree_val.add(arr[j], -arr[j]);
                    tree_num.add(arr[j], -1);
                    if (lpile.empty() || arr[j] <= lpile.top())
                        lpile.push(arr[j]);
                    else rpile.push(arr[j]);
                    if (lpile.size() > rpile.size() + 1) {
                        const int tmp = lpile.top(); lpile.pop();
                        rpile.push(tmp);
                    }
                    if (lpile.size() < rpile.size()) {
                        const int tmp = rpile.top(); rpile.pop();
                        lpile.push(tmp);
                    }
                }
            }
        }
        cout << dp[n][m] << '\n';
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}