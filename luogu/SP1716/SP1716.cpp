#include <iostream>
#include <algorithm>
#include <cstring>

#ifndef ONLINE_JUDGE
#define ONLINE_JUDGE
#endif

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

constexpr int MAXN = 50000, EXT = 10, INF = 0x3fffffff;

int N, A[MAXN + EXT];

struct Mat {
    int n, m, mp[3][3];
    Mat() {
        memset(mp, 0, sizeof(mp));
        n = 1, m = 3;
        mp[0][0] = mp[0][1] = -INF, mp[0][2] = 0;
    }
    Mat(const int n, const int m, const int num = 0) { init(n, m, num); }
    void init(const int n, const int m, const int num = 0) {
        this->n = n, this->m = m;
        if (n == 1) {
            mp[0][0] = -INF, mp[0][1] = -INF, mp[0][2] = 0;
        } else {
            mp[0][0] = num, mp[1][0] = -INF, mp[2][0] = num;
            mp[0][1] = num, mp[1][1] = 0, mp[2][1] = num;
            mp[0][2] = mp[1][2] = -INF, mp[2][2] = 0;
        }
    }
    Mat operator*(const Mat &oth) const {
        if(m != oth.n) {
            cout << "error\n";
            cout << 5 / A[0];
        }
        Mat rtn(n, oth.m);
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < oth.m; ++j) {
                rtn.mp[i][j] = -INF;
                for (int k = 0; k < m; ++k)
                    rtn.mp[i][j] = max(mp[i][k] + oth.mp[k][j], rtn.mp[i][j]);
            }
        }
        return rtn;
    }
    void operator*=(const Mat &oth) {
        *this = (*this) * oth;
    }
};

class SegTree {
    #define TC (nodes[i])
    #define LC (nodes[i << 1])
    #define RC (nodes[i << 1 | 1])
private:
    struct {
        int l, r;
        Mat mt;
    }nodes[(MAXN << 2) + EXT];
public:
    void init(const int i, const int L, const int R) {
        if (L == R) {
            TC = { L, R, Mat(3, 3, A[L]) };
        } else {
            const int mid = L + R >> 1;
            init(i << 1, L, mid);
            init(i << 1 | 1, mid + 1, R);
            TC = { L, R, LC.mt * RC.mt };
        }
    }
    void edit(const int i, const int targ, const int val) {
        if (TC.l == TC.r) {
            TC.mt.init(3, 3, val);
        } else {
            if (LC.r >= targ)
                edit(i << 1, targ, val);
            else if (RC.l <= targ)
                edit(i << 1 | 1, targ, val);
            else {
                cout << "error1\n";
                cout << 5 / A[0];
            }
            TC.mt = LC.mt * RC.mt;
        }
    }
    void query(const int i, const int L, const int R, Mat &ed) {
        if (L <= TC.l && TC.r <= R) {
            ed *= TC.mt;
        } else {
            if (LC.r >= L)
                query(i << 1, L, R, ed);
            if (RC.l <= R)
                query(i << 1 | 1, L, R, ed);
        }
    }
}tree;

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    cin >> N;
    for (int i = 1; i <= N; ++i)
        cin >> A[i];
    tree.init(1, 1, N);

    int Q, opt, x, y;
    cin >> Q;
    while (Q--) {
        cin >> opt >> x >> y;
        if (!opt) {
            tree.edit(1, x, y);
        } else {
            Mat ans(1, 3);
            tree.query(1, x, y, ans);
            cout << ans.mp[0][1] << '\n';
        }
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}