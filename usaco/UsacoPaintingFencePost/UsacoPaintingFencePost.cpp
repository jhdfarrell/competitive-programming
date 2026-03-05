#include <bits/stdc++.h>

#ifdef ONLINE_JUDGE
#define TEST
#else
#define TEST
#endif

#ifdef TEST
// #define FIO
#endif

#ifndef TEST
#define DEBUG
#endif

#define f first
#define s second

typedef long long ll;

using namespace std;

#ifdef DEBUG
constexpr bool debug = true;
#else
constexpr bool debug = false;
#endif

constexpr int maxn = 100010;
constexpr int maxp = 200010;

int xs[maxp], ys[maxp];

struct PXLess {
    const bool operator()(const int &inda, const int &indb) const {
        return xs[inda] != xs[indb] ? xs[inda] < xs[indb] : ys[inda] < ys[indb];
    }
};
struct PYLess {
    const bool operator()(const int &inda, const int &indb) const {
        return ys[inda] != ys[indb] ? ys[inda] < ys[indb] : xs[inda] < xs[indb];
    }
};

map<int, multiset<int, PXLess>> st_p_x;
map<int, multiset<int, PYLess>> st_p_y;
unordered_map<int, multiset<pair<int, int>>> mp_xs_st_l;
unordered_map<int, multiset<pair<int, int>>> mp_ys_st_l;
map<pair<int, int>, int> point_to_post;
vector<int> v[maxp];

const ll distPtP(const int a, const int b) {
    return abs(xs[a] - xs[b]) + abs(ys[a] - ys[b]);
}
inline ll connect(const int a, const int b) {
    v[a].push_back(b), v[b].push_back(a);
    if (xs[a] == xs[b])
        mp_xs_st_l[xs[a]].insert({ ys[a],ys[b] });
    if (ys[a] == ys[b])
        mp_ys_st_l[ys[a]].insert({ xs[a],xs[b] });
    return distPtP(a, b);
}
inline ll construct() {
    ll sum = 0;
    int lst;
    for (auto it = st_p_x.begin(); it != st_p_x.end(); ++it)
        for (auto itt = it->second.begin(); itt != it->second.end(); ++itt)
            lst = *itt, sum += connect(lst, *++itt);
    for (auto it = st_p_y.begin(); it != st_p_y.end(); ++it)
        for (auto itt = it->second.begin(); itt != it->second.end(); ++itt)
            lst = *itt, sum += connect(lst, *++itt);
    return sum;
}

inline pair<int, int> findNearest(const int &x, const int &y) {
    auto up = upper_bound(mp_xs_st_l[x].begin(), mp_xs_st_l[x].end(), (pair<int, int>) { y, y });
    if (mp_xs_st_l[x].size()) {
        const int fsx = (*--up).s;
        const int bsx = (*up).f;
        if (bsx <= y && y <= fsx)
            return { point_to_post[{x, bsx}], point_to_post[{x, fsx}] };
    }
    up = upper_bound(mp_ys_st_l[y].begin(), mp_ys_st_l[y].end(), (pair<int, int>) { x, x });
    if (mp_ys_st_l[y].size()) {
        const int fsy = (*--up).s;
        const int bsy = (*up).f;
        if (bsy <= x && x <= fsy)
            return { point_to_post[{bsy, y}], point_to_post[{fsy, y}] };
    }
    return {0, 0};
}

int cur = 1, ord[maxp];
ll tot_dis, dis[maxp];
bool vis[maxp];
void dfs(const int ind) {
    ord[ind] = cur;
    const int p = cur;
    vis[ind] = true;
    for (auto it = v[ind].begin(); it != v[ind].end(); ++it) {
        if (!vis[*it]) {
            dis[++cur] = dis[p] + distPtP(ind, *it);
            dfs(*it);
        }
    }
}

const int distPtC(const int a, const pair<int, int> b) {
    return abs(b.f - xs[a]) + abs(b.s - ys[a]);
}
int p;
inline int mins(const int &x1, const int &y1, const int &x2, const int &y2, const int &n1, const int &n2) {
    ll g[2];
    g[0] = dis[ord[n2]] - dis[ord[n1]] + distPtC(n1, { x1,y1 }) + distPtC(n2, { x2,y2 });
    g[1] = tot_dis - g[0];
    ll minn = 0x7fffffffffffffff; int min_ind = -1;
    for (int i = 0; i < 2; ++i)
        if (g[i] < minn)
            minn = g[i], min_ind = i;
    if (debug) cout << g[0] << ',' << g[1] << '\n';
    return min_ind;
}

const bool samePtC(const int a, const pair<int, int> b) {
    return distPtC(a, b) == 0;
}

int diff[maxp];

int main() {
    #ifdef FIO
    constexpr char *READ_FILE_NAME = "";
    constexpr char *WRITE_FILE_NAME = "";
    FILE *READ_FILE = freopen(READ_FILE_NAME, "r", stdin);
    FILE *WRITE_FILE = freopen(WRITE_FILE_NAME, "w", stdout);
    #endif
    
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    int n, edx = 0, edy = 0;

    cin >> n >> p;
    for (int i = 1; i <= p; ++i) {
        cin >> xs[i] >> ys[i];
        point_to_post[{xs[i], ys[i]}] = i;
        edx = max(edx, xs[i]), edy = max(edy, ys[i]);
        st_p_x[xs[i]].insert(i), st_p_y[ys[i]].insert(i);
    }
    
    construct();
    dfs(1);
    tot_dis = dis[p] + distPtP(1, p);
    dis[p + 1] = tot_dis, ord[p + 1] = p + 1;

    int x1, y1, x2, y2;
    while (n--) {
        cin >> x1 >> y1 >> x2 >> y2;
        pair<int, int> n1 = findNearest(x1, y1);
        pair<int, int> n2 = findNearest(x2, y2);
        if (debug) cout << n1.f << ',' << n1.s << ' ' << n2.f << ',' << n2.s << '\n';
        if (ord[n1.s] < ord[n1.f]) swap(n1.s, n1.f);
        if (ord[n2.s] < ord[n2.f]) swap(n2.s, n2.f);
        if (ord[n2.f] < ord[n1.f]) swap(n1, n2), swap(x1, x2), swap(y1, y2);
        if (n1.s == n2.s && n1.f == n2.f && !samePtC(n1.f, { x1,y1 }) && !samePtC(n1.s, { x1,y1 }) && !samePtC(n2.f, { x2,y2 }) && !samePtC(n2.s, { x2,y2 }))
            continue;
        if (ord[n1.f] == 1 && ord[n1.s] == p)
            swap(n1, n2), swap(y1, y2), swap(x1, x2), swap(n2.f, n2.s);
        if (n1.f == n2.f && distPtC(n1.f, { x1,y1 }) > distPtC(n2.f, { x2,y2 }))
            swap(n1, n2), swap(y1, y2), swap(x1, x2);
        if (debug) cout << n1.f << ',' << n1.s << ' ' << n2.f << ',' << n2.s << '\n';
        const int sw = mins(x1, y1, x2, y2, n1.s, n2.f);
        if (debug) cout << sw << '\n';
        switch (sw) {
            case 0:
                if (samePtC(n1.f, { x1,y1 }))
                    ++diff[ord[n1.f]];
                else ++diff[ord[n1.s]];
                if (samePtC(n2.s, { x2,y2 }))
                    --diff[ord[n2.s] + 1];
                else --diff[ord[n2.f] + 1];
                break;
            case 1:
                ++diff[1];
                if (samePtC(n1.s, { x1,y1 }))
                    --diff[ord[n1.s] + 1];
                else --diff[ord[n1.f] + 1];
                if (samePtC(n2.f, { x2,y2 }))
                    ++diff[ord[n2.f]];
                else ++diff[ord[n2.s]];
                break;
        }
        int oth[10];
        memcpy(oth, diff, sizeof(oth));
        for (int i = 1; i <= p; ++i)
            if (debug) cout << (oth[i] += oth[i - 1]) << ' ';
        if (debug) cout << '\n';
    }
    for (int i = 2; i <= p; ++i)
        diff[i] += diff[i - 1];

    for (int i = 1; i <= p; ++i)
        cout << diff[ord[i]] << '\n';

    #ifndef TEST
    while (true);
    #endif

    return 0;
}