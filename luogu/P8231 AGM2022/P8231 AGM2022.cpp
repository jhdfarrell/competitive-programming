#include <iostream>
#include <algorithm>
#include <functional>
#include <iomanip>
#include <map>
#include <unordered_map>
#include <set>
#include <cmath>
#include <vector>
#include <cstdlib>
#include <cassert>
#define rep(i, l, r) for (int i = l; i <= r; ++i)
#define per(i, r, l) for (int i = r; i >= l; --i)
using namespace std;
typedef long long ll;
typedef long double ld;

#define gc() getchar()
template <typename T>
inline void read(T & rtn) {
    char c;
    do c = gc();
    while (c < '0' || c > '9');
    rtn = 0;
    while (c >= '0' && c <= '9')
        rtn = (rtn << 3) + (rtn << 1) + c - '0', c = gc();
}

constexpr int mod = 1000000007;
constexpr int mmod(const int x) {
    return x < mod ? x >= 0 ? x : x + mod >= 0 ? x + mod : (x % mod + mod) % mod : x - mod < mod ? x - mod : x % mod;
}

constexpr int maxn = 505, maxq = 50010;

int n, m, q, t;

struct Query {
    int l, r, L, R, ans;
    ll b;
} ques[maxq];

struct Event {
    int x, y, z;
};

struct Day {
    int p;
    vector<Event> eves;
} days[maxq];

ll pre[maxn][maxn];

struct TreeArr2 {
    ll tree[maxn][maxn];
    constexpr int lowbit(const int x) { return x & -x; }
    inline void add(int x, int y, const ll d) {
        for (int i = x; i < maxn; i += lowbit(i))
            for (int j = y; j < maxn; j += lowbit(j))
                tree[i][j] += d;
    }
    inline ll query(int x, int y) {
        ll sum = 0LL;
        for (int i = x; i; i -= lowbit(i))
            for (int j = y; j; j -= lowbit(j))
                sum += tree[i][j];
        return sum;
    }
} tree;

auto treeEdit = [](const int L, const int R, const bool pos) {
    rep(i, L, R) for (auto &eve : days[i].eves) tree.add(eve.x, eve.y, pos ? eve.z : -eve.z);
};
auto ask = [](const int l, const int r, const int L, const int R) {
    return tree.query(L, R) - tree.query(L, r - 1) - tree.query(l - 1, R) + tree.query(l - 1, r - 1);
};

void solve(const int L, const int R, vector<int> &inds) {
    if (L == R) {
        treeEdit(L, R, false);
        for (int x : inds) ques[x].ans = (ask(ques[x].l, ques[x].r, ques[x].L, ques[x].R) >= ques[x].b ? L + 1 : L);
        treeEdit(L, R, true);
        return;
    }
    const int mid = L + R >> 1;
    treeEdit(L, mid, false);
    vector<int> lft, rig;
    for (int x : inds) {
        const bool pass = (ask(ques[x].l, ques[x].r, ques[x].L, ques[x].R) >= ques[x].b);
        if (pass) rig.push_back(x);
        else lft.push_back(x);
    }
    // rep(i, 1, n) {
    //     rep(j, 1, m) cout << ask(i, j, i, j) << ' ';
    //     cout << '\n';
    // }
    // cout << '\n';
    solve(mid + 1, R, rig);
    treeEdit(L, mid, true);
    solve(L, mid, lft);
}

int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    #endif

    cin >> n >> m;
    rep(i, 1, n) rep(j, 1, m)
        cin >> pre[i][j], tree.add(i, j, pre[i][j]);
    cin >> q;
    rep(i, 1, q) cin >> ques[i].l >> ques[i].r >> ques[i].L >> ques[i].R >> ques[i].b;
    cin >> t;
    rep(i, 1, t) {
        cin >> days[i].p;
        int x, y, z;
        rep(j, 1, days[i].p)
            cin >> x >> y >> z, days[i].eves.push_back({ x, y, z });
    }
    vector<int> allInd(q);
    rep(i, 0, q - 1) allInd[i] = i + 1;
    solve(1, t, allInd);
    rep(i, 1, q) cout << (ques[i].ans <= t ? ques[i].ans - 1 : -1) << ' ';
    cout << '\n';
    // rep(i, 1, n) rep(j, 1, m) assert(pre[i][j] == ask(i, j, i, j));

    return 0;
}