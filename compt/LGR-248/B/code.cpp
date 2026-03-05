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

constexpr int maxn = 100010 * 2;

struct Edge {
    int u, v;
} edges[maxn * 2];

int n, m, k, T, a[maxn], b[maxn];
unordered_map<int, bool> ex[maxn];

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    cin >> m >> k >> T;
    for (int i = 1, u, v; i <= m; ++i) {
        cin >> u >> v;
        ex[u][v] = ex[v][u] = true;
    }
    while (T--) {
        cin >> n;
        rep(i, 1, n) cin >> a[i];
        rep(i, 1, n) cin >> b[i];
        if (n == 2) {
            cout << (ex[a[1]][a[2]] && ex[b[1]][b[2]] || a[1] == b[1] && a[2] == b[2] ? "YES\n" : "NO\n");
        }
    }

    return 0;
}