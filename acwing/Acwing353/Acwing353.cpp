#include <cstdio>
#include <algorithm>
#include <vector>
#include <unordered_map>
#include <stack>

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

using namespace std;

#ifdef DEBUG
constexpr bool debug = true;
#else
constexpr bool debug = false;
#endif

constexpr int maxn = 100010, maxz = 100010, mlg = 18, inf = 0x3f3f3f3f;

void read(int &rtn) {
    char c = getchar();
    rtn = 0;
    while (c < '0' || c > '9')
        c = getchar();
    while (c >= '0' && c <= '9')
        rtn = (rtn << 3) + (rtn << 1) + c - 48, c = getchar();
}

class SegNode {
private:
    int l, r, mx;
    SegNode *lc, *rc;
    static int cnt_pool;
    static SegNode pool[maxn * mlg << 3];
public:
    SegNode() {}
    SegNode(int l, int r, int mx, SegNode *lc, SegNode *rc) : l(l), r(r), mx(mx), lc(lc), rc(rc) {}
    static SegNode *newSegNode(int l, int r, int mx, SegNode *lc, SegNode *rc) {
        return &(pool[++cnt_pool] = SegNode(l, r, mx, lc, rc));
    }
    void operator+=(const SegNode &oth) {
        if (l == r) {
            mx += oth.mx;
            return;
        }
        if (lc == nullptr) lc = oth.lc;
        else if (oth.lc != nullptr) (*lc) += *oth.lc;
        if (rc == nullptr) rc = oth.rc;
        else if (oth.rc != nullptr) (*rc) += *oth.rc;
        mx = max(lc != nullptr ? lc->mx : -inf, rc != nullptr ? rc->mx : -inf);
    }
    void put(int ind, int num) {
        if (l == r) {
            mx += num;
            return;
        }
        const int mid = l + r >> 1;
        if (ind <= mid) {
            if (lc == nullptr) lc = newSegNode(l, mid, 0, nullptr, nullptr);
            lc->put(ind, num);
            mx = lc->mx;
            if (rc != nullptr) mx = max(mx, rc->mx);
        } else {
            if (rc == nullptr) rc = newSegNode(mid + 1, r, 0, nullptr, nullptr);
            rc->put(ind, num);
            mx = rc->mx;
            if (lc != nullptr) mx = max(mx, lc->mx);
        }
    }
    int getMaxInd() {
        if (!mx) return 0;
        if (l == r) return l;
        if (lc != nullptr && lc->mx == mx)
            return lc->getMaxInd();
        if (rc != nullptr)
            return rc->getMaxInd();
        return 0;
    }
} *nodes[maxn];
int SegNode::cnt_pool = 0;
SegNode SegNode::pool[maxn * mlg << 3];

int Z, n, dep[maxn], st[mlg][maxn];
vector<int> V[maxn];

void construct(int x, int fa) {
    // dep[x] = dep[fa] + 1;
    // nodes[x] = SegNode::newSegNode(1, Z, 0, nullptr, nullptr);
    // st[0][x] = fa;
    // for (int v : V[x]) {
    //     if (v == fa) continue;
    //     construct(v, x);
    // }
    stack<pair<pair<int, int>, int>> stk;
    stk.push({ {x, fa}, 0 });
    while (!stk.empty()) {
        pair<pair<int, int>, int> &top = stk.top();
        const int u = top.first.first, fa = top.first.second;
        if (!top.second) {
            dep[u] = dep[fa] + 1;
            nodes[u] = SegNode::newSegNode(1, Z, 0, nullptr, nullptr);
            st[0][u] = fa;
        }
        if (top.second < V[u].size() && V[u][top.second] == fa)
            ++top.second;
        if (top.second < V[u].size()) {
            stk.push({ {V[u][top.second], u}, 0 });
            ++top.second;
        } else stk.pop();
    }
}

void initSt() {
    for (int k = 1; k < mlg; ++k)
        for (int i = 1; i <= n; ++i)
            st[k][i] = st[k - 1][st[k - 1][i]];
}

int getLca(int x, int y) {
    if (dep[x] < dep[y]) swap(x, y);
    for (int k = mlg - 1; ~k; --k)
        if (dep[st[k][x]] >= dep[y])
            x = st[k][x];
    if (x == y) return x;
    for (int k = mlg - 1; ~k; --k)
        if (st[k][x] != st[k][y])
            x = st[k][x], y = st[k][y];
    return st[0][x];
}

int ans[maxn];
ll beg;
void merge(int x, int fa) {
    // for (int v : V[x]) {
    //     if (v == fa) continue;
    //     merge(v, x);
    //     *nodes[x] += *nodes[v];
    // }
    // ans[x] = nodes[x]->getMaxInd();
    stack<pair<pair<int, int>, int>> stk;
    stk.push({ {x, fa}, 0 });
    while (!stk.empty()) {
        pair<pair<int, int>, int> &top = stk.top();
        const int u = top.first.first, fa = top.first.second;
        if (top.second)
            *nodes[u] += *nodes[V[u][top.second - 1]];
        if (top.second < V[u].size() && V[u][top.second] == fa)
            ++top.second;
        if (top.second == V[u].size()) {
            ans[u] = nodes[u]->getMaxInd();
            stk.pop();
        } else {
            stk.push({ {V[u][top.second], u}, 0 });
            ++top.second;
        }
    }
}
vector<pair<int, int>> myputs[maxn];
int main() {
    // type in your program here
    int m, u, v, z; read(n), read(m);
    for (int i = 1; i < n; ++i)
        read(u), read(v), V[u].push_back(v), V[v].push_back(u);
    struct Node { int u, v, z; };
    vector<Node> uvzs;
    vector<int> zs;
    while (m--) {
        read(u), read(v), read(z);
        uvzs.push_back({ u, v, z });
        zs.push_back(z);
    }
    sort(zs.begin(), zs.end());
    Z = unique(zs.begin(), zs.end()) - zs.begin();
    zs.resize(Z);
    construct(1, 0);
    initSt();
    for (auto &uvz : uvzs) {
        const int u = uvz.u, v = uvz.v, z = lower_bound(zs.begin(), zs.end(), uvz.z) - zs.begin() + 1;
        const int lca = getLca(u, v);
        // nodes[u]->put(z, 1), nodes[v]->put(z, 1), nodes[lca]->put(z, -1);
        myputs[u].push_back({ z,1 }), myputs[v].push_back({ z,1 }), myputs[lca].push_back({ z,-1 });
        // if (lca != 1) nodes[st[0][lca]]->put(z, -1);
        if (lca != 1) myputs[st[0][lca]].push_back({ z,-1 });
    }
    for (int i = 1; i <= n; ++i) {
        sort(myputs[i].begin(), myputs[i].end());
        for (int j = 0; j < myputs[i].size(); ++j) {
            int sz = myputs[i][j].second;
            while (j + 1 < myputs[i].size() && myputs[i][j + 1].first == myputs[i][j].first)
                sz += myputs[i][++j].second;
            nodes[i]->put(myputs[i][j].first, sz);
        }
    }
    merge(1, 0);
    for (int i = 1; i <= n; ++i)
        printf("%d\n", (ans[i] ? zs[ans[i] - 1] : 0));

    #ifndef TEST
    while (true);
    #endif

    return 0;
}