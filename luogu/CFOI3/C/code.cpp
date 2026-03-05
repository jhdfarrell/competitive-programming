// #include <bits/stdc++.h>
#include <algorithm>
#include <cstring>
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
// #define mp make_pair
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

struct Mat {
    vector<vector<int>> arr;
    Mat(int n, int m) {
        arr.resize(n, vector<int>(m, 0));
    }
    void identity() {
        assert(arr.size() == arr[0].size());
        for (int i = 0; i < arr.size(); ++i)
            for (int j = 0; j < arr.size(); ++j)
                arr[i][j] = (i == j);
    }
};

Mat operator*(const Mat& a, const Mat& b) {
    Mat rtn(a.arr.size(), b.arr[0].size());
    for (int i = 0; i < a.arr.size(); ++i) {
        for (int j = 0; j < b.arr[0].size(); ++j) {
            int s = 0;
            for (int k = 0; k < a.arr[0].size(); ++k)
                s = (s + (ll)a.arr[i][k] * b.arr[k][j]) % mod;
            rtn.arr[i][j] = s;
        }
    }
    return rtn;
}

Mat fstpow(Mat base, int exp) {
    assert(base.arr.size() == base.arr[0].size());
    Mat rtn = base;
    rtn.identity();
    while (exp) {
        if (exp & 1)
            rtn = rtn * base;
        base = base * base, exp >>= 1;
    }
    return rtn;
}

constexpr int maxm = 20010;

ll n;
int m;
struct Points {
    int row;
    ll col;
    constexpr bool operator<(const Points& oth) const {
        return col < oth.col;
    }
} pts[maxm];

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    cin >> n >> m;
    map<ll, int> st;
    rep(i, 1, m) {
        cin >> pts[i].row >> pts[i].col;
        st[pts[i].col] |= pts[i].row;
    }
    st[n + 1] = 3;

    Mat vec(3, 1);
    vec.arr[0][0] = 0, vec.arr[1][0] = 0, vec.arr[2][0] = 1;
    Mat turn(3, 3);
    turn.arr[0][0] = 1;
    turn.arr[0][1] = 1;
    turn.arr[0][2] = 2;
    turn.arr[1][0] = 1;
    turn.arr[1][1] = 1;
    turn.arr[1][2] = 2;
    turn.arr[2][0] = 1;
    turn.arr[2][1] = 1;
    turn.arr[2][2] = 1;

    int col = 0;
    for (auto p : st) {
        const int nxt_col = p.first, filled = p.second;
        if (nxt_col > col + 1) {
            const int exp = nxt_col - col - 1;
            const Mat lft = fstpow(turn, exp);
            vec = lft * vec;
            col = nxt_col - 1;
        }

        vector<vector<int>> lst = vec.arr;
        vector<vector<int>> dp(3, vector<int>(1, 0));
        assert(filled != 0);
        if (filled == 1) {
            dp[0][0] = (lst[0][0] + lst[1][0] + lst[2][0]) % mod;
            dp[1][0] = 0;
            dp[2][0] = (lst[0][0] + lst[1][0] + lst[2][0]) % mod;
        } else if (filled == 2) {
            dp[0][0] = 0;
            dp[1][0] = (lst[0][0] + lst[1][0] + lst[2][0]) % mod;
            dp[2][0] = (lst[0][0] + lst[1][0] + lst[2][0]) % mod;
        } else {
            dp[0][0] = 0;
            dp[1][0] = 0;
            dp[2][0] = (lst[0][0] + lst[1][0] + lst[2][0]) % mod;
        }

        vec.arr = dp;
        col = nxt_col;
    }

    ll ans = vec.arr[2][0];
    ans = (ans % mod + mod) % mod;
    cout << ans << '\n';

    return 0;
}