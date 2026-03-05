// #include <bits/stdc++.h>
#include <iostream>
#include <algorithm>
#include <cstdio>
#include <functional>
#include <algorithm>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <set>
#include <unordered_map>
#include <map>
#include <queue>
#include <cassert>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef long double ld;
#define rep(i, l, r) for (int i = (l); i <= (r); ++i)
#define per(i, r, l) for (int i = (r); i >= (l); --i)

#ifdef ONLINE_JUDGE
constexpr int maxn = 500010, maxk = 24, inf = 0x3f3f3f3f;
#else
constexpr int maxn = 100, maxk = 24, inf = 0x3f3f3f3f;
#endif

template <typename T>
void umin(T & rtn, T val) {
    if (val < rtn) rtn = val;
}
template <typename T>
void umax(T & rtn, T val) {
    if (val > rtn) rtn = val;
}

int f[maxk][maxn];

int nxt[26][maxn];

int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    #endif

    int k; cin >> k;
    string S, T; cin >> S >> T;
    int n = S.length(), m = T.length();
    S = " " + S, T = " " + T;
    rep(i, 0, 25) nxt[i][n + 1] = n + 1;
    rep(j, 0, 25) per(i, n, 1) nxt[j][i] = (S[i] == 'a' + j ? i : nxt[j][i + 1]);

    rep(j, 1, n) f[0][j] = -1;
    
    rep(i, 0, k - 1) {
        rep(j, 0, n) {
            if (!~f[i][j]) continue;
            if (f[i][j] >= m) continue;
            // if (f[i][j] + 1 == 4) {
            //     cout << "";
            // }
            umax(f[i + 1][j], f[i][j] + 1);
            umax(f[i + 1][j + 1], f[i][j] + 1);
            const int nw_j = nxt[T[f[i][j] + 1] - 'a'][j + 1];
            if (nw_j > n) continue;
            const int nw_i = nw_j - j - 1;
            if (nw_i > k) continue;
            umax(f[nw_i][nw_j], f[i][j] + 1);
        }
    }

    rep(i, 0, k) {
        rep(j, 0, n) {
            if (f[i][j] >= m && i + n - j <= k) {
                cout << "Yes\n";
                return 0;
            }
        }
    }
    cout << "No\n";

    return 0;
}
