// #include <bits/stdc++.h>
#include <algorithm>
#include <iostream>
#include <iomanip>
#include <set>
#include <map>
#include <unordered_map>
#include <vector>
#include <functional>
#include <cstdlib>
#include <cmath>
#include <cassert>
#include <stack>
#include <queue>
using namespace std;
typedef long long ll;
// #define int ll
#define mp make_pair
#define pii pair<int, int>
#define fi first
#define se second
#define veci vector<int>
#define rep(i, l, r) for (int (i) = (l); (i) <= (r); ++(i))
#define per(i, r, l) for (int (i) = (r); (i) >= (l); --(i))

constexpr int mod = 1000000007;
inline int mmod(const int x) { return x < mod ? x >= 0 ? x : x + mod >= 0 ? x + mod : (x % mod + mod) % mod : x - mod < mod ? x - mod : x % mod; }
inline ll mmod(const ll x) { return x < mod ? x >= 0 ? x : x + mod >= 0 ? x + mod : (x % mod + mod) % mod : x - mod < mod ? x - mod : x % mod; }

struct TreeArr {
    veci arr;
    int n;
    TreeArr(int n) : n(n) {
        arr.resize(n + 10, 0);
    }
    constexpr int lowbit(int x) { return x & -x; }
    void add(int x, int d) {
        x += n / 2;
        for (; x <= n; x += lowbit(x))
            arr[x] += d;
    }
    int ask(int x) {
        x += n / 2;
        int rtn = 0;
        for (; x; x -= lowbit(x))
            rtn += arr[x];
        return rtn;
    }
};

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    // int T; cin >> T;
    int T = 1;
    while (T--) {
        int n;
        cin >> n;
        string str;
        cin >> str;
        str = " " + str;

        veci s(n + 1, 0);
        rep(i, 1, n)
            s[i] = s[i - 1] + (str[i] == '0');

        ll ans = 0LL;

        vector<TreeArr> tree(4, TreeArr(8 * n + 20));
        tree[0].add(4 * 0 - 3 * 0, 1);
        for (int i = 1; i <= n; ++i) {
            // const int special_mod_for_j = ((i - 3) % 4 + 4) % 4;
            // for (int j = 0; j < i; ++j) {
            //     if (j % 4 != special_mod_for_j) {
            //         const int cont = (4 * s[i] - 3 * i > 4 * s[j] - 3 * j + 1);
            //         if (cont)
            //             cerr << j << ' ' << i << '\n';
            //         ans += cont;
            //     } else {
            //         const int cont = (4 * s[i] - 3 * i > 4 * s[j] - 3 * j - 5);
            //         if (cont)
            //             cerr << j << ' ' << i << '\n';
            //         ans += cont;
            //     }
            // }

            const int special_mod_for_j = ((i - 3) % 4 + 4) % 4;
            for (int j = 0; j < 4; ++j) {
                if (j != special_mod_for_j) {
                    const int cont = tree[j].ask(4 * s[i] - 3 * i - 2);
                    ans += cont;
                } else {
                    const int cont = tree[j].ask(4 * s[i] - 3 * i + 4);
                    ans += cont;
                }
            }
            const int modi = i % 4;
            tree[modi].add(4 * s[i] - 3 * i, 1);
        }

        cout << ans << '\n';
    }

    return 0;
}