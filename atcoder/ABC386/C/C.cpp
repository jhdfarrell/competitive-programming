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

constexpr int maxn = 500010, maxk = 24, inf = 0x3f3f3f3f;

template <typename T>
void umin(T & rtn, T val) {
    if (val < rtn) rtn = val;
}
template <typename T>
void umax(T & rtn, T val) {
    if (val > rtn) rtn = val;
}

int f[maxn][maxk];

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

    int pre = 0;
    for (int i = 1; i <= min(n, m); ++i)
        if (S[i] == T[i]) ++pre;
        else break;
    int suf = 0;
    for (int i = 1; i <= min(n, m); ++i)
        if (S[n - i + 1] == T[m - i + 1]) ++suf;
        else break;
    if (pre + suf + 1 >= m && n >= m - 1 && n <= m + 1) cout << "Yes";
    else cout << "No";

    return 0;
}
