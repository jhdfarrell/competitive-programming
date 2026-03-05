// #include <bits/stdc++.h>
#include <iostream>
#include <algorithm>
#include <iomanip>
#include <cstdlib>
#include <string>
#include <cstring>
#include <set>
#include <unordered_map>
#include <map>
#include <vector>
#include <queue>
#include <stack>
#include <cassert>
using namespace std;
typedef long long ll;

// #define CSPS_HUIDONG_JIN_SCIE

constexpr int mod = 998244353;
constexpr int maxn = 64, maxm = 5010;

int fstpow(int base, int exp) {
    base %= mod;
    if (base == 0 && exp != 0)
        return 0;
    exp %= mod - 1;
    int rtn = 1;
    while (exp) {
        if (exp & 1)
            rtn = (ll)rtn * base % mod;
        base = (ll)base * base % mod;
        exp >>= 1;
    }
    return rtn;
}

int rev(int x) {
    return fstpow(x, mod - 2);
}

struct Num {
    int p, q;
    inline Num() {
        p = 0;
        q = 1;
    }
    inline Num(int val) {
        p = val;
        q = 1;
    }
    inline Num(const Num& oth) {
        p = oth.p;
        q = oth.q;
    }
    inline Num operator*(const Num& oth) const {
        Num rtn(p);
        rtn.p *= oth.p;
        rtn.q *= oth.q;
        return rtn;
    }
    inline Num operator+(const Num& oth) const {
        Num rtn(0);
        rtn.p = ((ll)p * rev(oth.q) + (ll)oth.p * rev(rtn.q)) % mod;
        rtn.q = rtn.q * oth.q;
        return rtn;
    }
    inline void operator+=(const Num& oth) {
        *this = (*this) + oth;
    }
    inline void operator*=(const Num& oth) {
        *this = (*this) * oth;
    }
    inline bool operator==(const Num& oth) const {
        return (ll)p * q % mod == (ll)oth.p * oth.q % mod;
    }
    inline void print() const {
        cout << "p: " << p << "\tq(actual): " << rev(q) << "\tq(stored): " << q << '\n';
    }
    inline double to_double() const {
        return (double)p / rev(q);
    }
    inline void mod_self() {
        p = (p % mod + mod) % mod;
        q = (q % mod + mod) % mod;
    }
};

struct Mat {
    vector<vector<Num>> mt;
    int row, col;
    Mat() {
        row = 0, col = 0;
    }
    Mat(int row, int col) : row(row), col(col) {
        mt.resize(row + 1, vector<Num>(col + 1));
    }
    Mat(const Mat& oth) {
        row = oth.row, col = oth.col, mt = oth.mt;
    }
    inline void make_identity() {
        for (int i = 1; i <= row; ++i)
            for (int j = 1; j <= col; ++j)
                mt[i][j] = Num(0);
        for (int i = 1; i <= row && i <= col; ++i)
            mt[i][i] = Num(1);
    }
    inline void print() const {
        for (int i = 1; i <= row; ++i) {
            for (int j = 1; j <= col; ++j) {
                // cout << once_inner_transform.mt[i][j].to_double() << ' ';
                cout << "row " << i << " col" << j << '\n';
                mt[i][j].print();
            }
            cout << '\n';
        }
    }
    inline bool operator==(const Mat& oth) const {
        if (row != oth.row || col != oth.col)
            return false;
        bool rtn = true;
        for (int i = 1; i <= row; ++i)
            for (int j = 1; j <= col; ++j)
                rtn &= (mt[i][j] == oth.mt[i][j]);
        return rtn;
    }
    inline Mat operator+(const Mat& oth) const {
        Mat rtn(row, col);
        for (int i = 1; i <= row; ++i)
            for (int j = 1; j <= col; ++j)
                rtn.mt[i][j] = mt[i][j] + oth.mt[i][j];
        return rtn;
    }
    inline void operator+=(const Mat& oth) {
        (*this) = (*this) + oth;
    }
    inline Mat operator*(const Mat& oth) const {
        Mat rtn(row, oth.col);
        for (int i = 1; i <= row; ++i)
            for (int j = 1; j <= oth.col; ++j)
                for (int k = 1; k <= col; ++k)
                    rtn.mt[i][j] += mt[i][k] * oth.mt[k][j];
        return rtn;
    }
    inline void operator*=(const Mat& oth) {
        (*this) = (*this) * oth;
    }
    inline void fstpow(int exp) {
        Mat new_this = Mat(row, col);
        new_this.make_identity();
        while (exp) {
            if (exp & 1) {
                new_this *= (*this);
            }
            (*this) *= (*this);
            exp >>= 1;
        }
        (*this) = new_this;
    }
    inline Mat exp_to_infinity() {
        Mat rtn = Mat(*this);
        while (true) {
            const Mat lst(rtn);
            (rtn) *= (rtn);
            lst.print();
            rtn.print();
            if (lst == rtn)
                break;
        }
        return rtn;
    }
};

int n, m, t, k;
vector<int> inner_V[maxn], inter_V[maxn];

struct Jump {
    int x, u, y, v;
} jumps[maxn];

int n_stop_period, stop_periods[maxn];
vector<Jump> jumps_by_stop_id[maxn];
Mat added[maxn];

map<int, int> discretize_stop;

int main() {
#ifdef CSPS_HUIDONG_JIN_SCIE
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    freopen(".in", "r", stdin); freopen(".out", "w", stdout);
    freopen(".in", "r", stdin); freopen(".my", "w", stdout);
#endif

    cin >> n >> m >> t >> k;
    for (int i = 1, u, v; i <= m; ++i) {
        cin >> u >> v;
        inner_V[u].push_back(v);
    }
    for (int i = 1, x, u, y, v; i <= t; ++i) {
        cin >> x >> u >> y >> v;
        stop_periods[++n_stop_period] = x;
        stop_periods[++n_stop_period] = y;
        jumps[i] = { x, u, y, v };
    }

    sort(stop_periods + 1, stop_periods + n_stop_period + 1);
    n_stop_period = unique(stop_periods + 1, stop_periods + n_stop_period + 1) - stop_periods - 1;
    for (int i = 1; i <= n_stop_period; ++i) {
        discretize_stop[stop_periods[i]] = i;
    }
    for (int i = 1; i <= t; ++i) {
        const int stop_id = discretize_stop[jumps[i].x];
        jumps_by_stop_id[stop_id].push_back(jumps[i]);
    }

    Mat once_inner_transform(n * 3, n * 3);
    vector<int> deg_out(n + 1, 0);
    for (int u = 1; u <= n; ++u) {
        for (int v : inner_V[u]) {
            ++deg_out[u];
            once_inner_transform.mt[u][v].p += 1;
        }
    }
    for (int u = 1; u <= n; ++u)
        for (int v = 1; v <= n; ++v)
            once_inner_transform.mt[u][v].q = max(rev(deg_out[u]), 1);
    Mat inner_transform = once_inner_transform.exp_to_infinity();

    cout << "once_inner\n";
    once_inner_transform.print();
    cout << "\ninner\n";
    inner_transform.print();

    // int cur_period = 0;
    // Mat v(1, n * 3);
    // v.mt[1][1] = Num(1);
    // for (int stop_id = 1; stop_id <= n_stop_period; ++stop_id) {
    //     if (cur_period < stop_periods[stop_id]) {
    //         v = v * inner_transform.fstpow(stop_periods[stop_id] - cur_period);
    //     }

    //     Mat cur_stop_transform(inner_transform);
    //     for (Jump& jump : jumps_by_stop_id[stop_id]) {
    //         const int x = jump.x, u = jump.u, y = jump.y, v = jump.v;
    //         for (int j = 1; j <= n * 3; ++j)
    //             cur_stop_transform.mt[u][j] = 
    //         if (x == y) {
    //             cur_stop_transform.mt[u][v].
    //         } else {
    //             cur_stop_transform.mt[u][v + n * 2] = Num(1);
    //         }
    //     }
    // }

    return 0;
}