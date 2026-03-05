#include <iostream>
#include <cstdio>
#include <stack>
#include <algorithm>
#include <cstring>
// #include <ctime>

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
// #define int ll

using namespace std;

#ifdef DEBUG
constexpr bool debug = true;
#else
constexpr bool debug = false;
#endif

constexpr int maxm = 160000, maxq = 10000, maxw = maxm + (maxq << 2), ext = 10;

int cnt_query, S, W, N, out[maxq + ext];

struct Opera {
    static int nopera;
    int ord, type, x, y, a;
    constexpr bool operator<(const Opera &oth) const {
        return x != oth.x ? x < oth.x : (type == 0 || type == 3) && (oth.type != 0 && oth.type != 3);
    }
} operas[maxw + ext], tmp[maxw + ext];
int Opera::nopera = 0;

class TreeArray {
private:
    int arr[maxw + ext];
    stack<int> footprint;
    constexpr int lowbit(const int x) const { return x & -x; }
public:
    int sz;
    void add(int x, const int d) {
        for (; x <= maxw; x += lowbit(x))
            arr[x] += d, footprint.push(x);
    }
    int query(int x) {
        int rtn = 0;
        for (; x; x -= lowbit(x))
            rtn += arr[x];
        return rtn;
    }
    void clear() {
        while (!footprint.empty()) {
            arr[footprint.top()] = 0;
            footprint.pop();
        }
    }
} tree;

void input() {
    int opt, a, x[2], y[2];
    cin >> S >> W;
    while (true) {
        cin >> opt;
        if (opt == 1) {
            cin >> x[0] >> y[0] >> a;
            operas[++Opera::nopera] = { 0, 0, x[0], y[0], a };
        } else if (opt == 2) {
            cin >> x[0] >> y[0] >> x[1] >> y[1];
            operas[++Opera::nopera] = { ++cnt_query, 1, x[1], y[1], 0 };
            operas[++Opera::nopera] = { cnt_query, 1, x[0] - 1, y[0] - 1, 0 };
            operas[++Opera::nopera] = { cnt_query, -1, x[1], y[0] - 1, 0 };
            operas[++Opera::nopera] = { cnt_query, -1, x[0] - 1, y[1], 0 };
        } else break;
    }
}

void output() {
    for (int i = 1; i <= cnt_query; ++i)
        cout << out[i] << '\n';
}

int ys[maxw + ext];
void discretize() {
    int cnt_y = 0;
    for (int i = 1; i <= Opera::nopera; ++i)
        ys[++cnt_y] = operas[i].y;
    sort(ys + 1, ys + cnt_y + 1);
    tree.sz = unique(ys + 1, ys + cnt_y + 1) - ys - 1;
    for (int i = 1; i <= Opera::nopera; ++i)
        operas[i].y = lower_bound(ys + 1, ys + tree.sz + 1, operas[i].y) - ys;
}

int cnt = 0, st;
void solve(const int l, const int r) {
    if (l == r) return;
    const int mid = l + r >> 1;
    solve(l, mid), solve(mid + 1, r);
    for (int i = l; i <= mid; ++i)
        if (operas[i].type)
            operas[i].type += 3;
    for (int i = mid + 1; i <= r; ++i)
        if (!operas[i].type)
            operas[i].type += 3;
    // sort(operas + l, operas + r + 1);
    // memcpy(tmp + l, operas + l, sizeof(Opera) * (r - l + 1));
    for (int i = l; i <= r; ++i) tmp[i] = operas[i];
    for (int i = l; i < mid; ++i)if (tmp[i + 1] < tmp[i])
        while (true);
    for (int i = mid + 1; i < r; ++i)if (tmp[i + 1] < tmp[i])
        while (true);
    int lt = l, rt = mid + 1;
    for (int i = l; i <= r; ++i) {
        if (lt <= mid && (tmp[lt] < tmp[rt] || rt > r))
            operas[i] = tmp[lt], ++lt;
        else operas[i] = tmp[rt], ++rt;
    }
    if (lt != mid + 1 || rt != r + 1)while (true);
    for (int i = l; i < r; ++i)if (operas[i + 1] < operas[i])
        while (true);
    tree.clear();
    for (int i = l; i <= r; ++i) {
        if (operas[i].type >= 2) continue;
        if (operas[i].type) {
            out[operas[i].ord] += (operas[i].type == 1 ? tree.query(operas[i].y) : -tree.query(operas[i].y));
        } else {
            tree.add(operas[i].y, operas[i].a);
        }
    }
    for (int i = l; i <= r; ++i)
        if (operas[i].type >= 2)
            operas[i].type -= 3;
}

signed main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    input();
    discretize();
    solve(1, Opera::nopera);
    output();

    #ifndef TEST
    while (true);
    #endif

    return 0;
}