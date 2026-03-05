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
#define rep(i, l, r) for (int (i) = (l); (i) <= (r); ++(i))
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

constexpr int maxn = 1010;

int n;
struct Point {
    int x, y;
} points[maxn][maxn];
struct Line {
    Point a, b;
    Line(Point a, Point b) : a(a), b(b) {}
    void sort() {
        if (a.x > b.x)
            swap(a, b);
    }
};

bool same(Line& a, Line& b) {
    // 处理两个线段共一段线的情况
}

bool inter(Line& a, Line& b) {
    // 处理两个线段相交的情况
}

int mn;
pair<int, int> cur[maxn], sol[maxn];
void dfs(int id) {
    if (id == n + 1) {
        int cnt = 0;
        for (int i = 1; i < n; ++i) {
            for (int j = i + 1; j <= n; ++j) {
                Line a = Line(points[i][cur[i].fi], points[i][cur[i].se]), b = Line(points[j][cur[j].fi], points[j][cur[j].se]);
                a.sort(), b.sort();
                if (same(a, b))
                    cnt = inf_int;
                if (inter(a, b))
                    ++cnt;
            }
        }
        cnt = min(cnt, inf_int);
        if (cnt <= mn) {
            mn = cnt;
            rep(i, 1, n)
                sol[i] = cur[i];
        }
    }
}

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int T; cin >> T;
    while (T--) {
        cin >> n;
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= n + 1; ++j)
                cin >> points[i][j].x >> points[i][j].y;

        mn = inf_int;
        dfs(1);

        rep(i, 1, n) {
            cout << sol[i].fi << ' ' << sol[i].se << '\n';
        }
    }

    return 0;
}