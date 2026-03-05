// #include <bits/stdc++.h>
#include <algorithm>
#include <iostream>
#include <iomanip>
#include <set>
#include <map>
#include <unordered_map>
#include <cstdio>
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
#define pb push_back
#define eb emplace_back
#define fi first
#define se second
#define rep(k, l, r) for (int (i) = (l); (i) <= (r); ++(i))
#define per(i, r, l) for (int (i) = (r); (i) >= (l); --(i))

constexpr int inf_int = 0x3fffffff;
constexpr ll inf_ll = 0x3fffffffffffffffLL;

constexpr int mod = 1000000007;
int fstpow(int base, int exp) {
    int rtn = 1;
    while (exp) {
        if (exp & 1)
            rtn = (ll)rtn * base % mod;
        base = (ll)base * base % mod, exp >>= 1;
    }
    return rtn;
}
int rev(int n) {
    return fstpow(n, mod - 2);
}
int supermod(int x) {
    return (x >= mod ? x % mod : x < 0 ? x % mod + mod : x);
}
ll supermod(ll x) {
    return (x >= mod ? x % mod : x < 0LL ? x % mod + mod : x);
}

bool check(string ans) {
    const int n = ans.length() - 1;
    rep(i, 1, n - 1)
        if (ans[i] == ans[i + 1])
            return false;
    rep(i, 1, n - 2)
        if ((ans[i] == 'M' && ans[i + 1] == 'I' && ans[i + 2] == 'T' || ans[i] == 'T' && ans[i + 1] == 'I' && ans[i + 2] == 'M'))
            return false;
    return true;
}

bool found = false;
string cur;
bool dfs(int i, int M, int T, int I, int n) {
    if (found)
        return true;
    if (i == n + 1) {
        if (check(cur)) {
            found = true;
            return true;
        }
        return false;
    }
    if (M)
        cur[i] = 'M',
        dfs(i + 1, M - 1, T, I, n);
    if (found)
        return true;
    if (I)
        cur[i] = 'I',
        dfs(i + 1, M, T, I - 1, n);
    if (found)
        return true;
    if (T)
        cur[i] = 'T',
        dfs(i + 1, M, T - 1, I, n);
    return found;
}

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int T; cin >> T;
    while (T--) {
        int M, T, I;
        cin >> M >> I >> T;
        const int n = M + T + I;

        found = false;
        cur.resize(n + 1, ' ');
        if (dfs(1, M, T, I, n)) {
            cout << "YES\n" << cur << '\n';
        } else {
            cout << "NO\n";
        }
    }

    return 0;
}