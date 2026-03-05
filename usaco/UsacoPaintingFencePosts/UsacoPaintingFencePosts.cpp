#include <vector>
#include <iostream>
#include <unordered_map>
#include <algorithm>
#include <cassert>
#include <functional>

#ifdef ONLINE_JUDGE
#define TEST
#else
// #define TEST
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

int n, p, xs[maxp], ys[maxp], ord[maxp], ords[maxp];
ll dis[maxp];
unordered_map<int, vector<pair<int, int>>> by_x, by_y;
vector<int> V[maxp];

struct Point {
    int lst, w;
    constexpr int lstPost() {
        return lst;
    }
    constexpr int nxtPost() {
        return w ? ords[ord[lst] + 1] : lst;
    }
    inline ll W() {
        return dis[ord[lst]] + w;
    }
};

constexpr int dist(const pair<int, int> p1, const pair<int, int> p2) {
    return abs(p1.f - p2.f) + abs(p1.s - p2.s);
}

inline void outArr(const int arr[], const int n) {
    for (int i = 1; i <= n; ++i)
        cout << arr[i] << ' ';
    cout << '\n';
}

inline void inputPosts() {
    cin >> n >> p;
    for (int i = 1; i <= p; ++i) {
        cin >> xs[i] >> ys[i];
        by_x[xs[i]].push_back({ ys[i],i });
        by_y[ys[i]].push_back({ xs[i],i });
    }
}

inline void connectRegion() {
    for (auto &it : by_x) {
        sort(it.s.begin(), it.s.end());
        for (int i = 0; i < it.s.size(); ++i)
            V[it.s[i].s].push_back(it.s[i ^ 1].s);
    }
    for (auto &it : by_y) {
        sort(it.s.begin(), it.s.end());
        for (int i = 0; i < it.s.size(); ++i)
            V[it.s[i].s].push_back(it.s[i ^ 1].s);
    }
}

bool vis[maxp];
int cnt = 0;
inline void orderRegion(const int ind = 1) {
    vis[ind] = true;
    ord[ind] = ++cnt;
    ords[cnt] = ind;
    for (int v : V[ind])
        if (!vis[v])
            dis[cnt + 1] = dis[cnt] + dist({ xs[ind],ys[ind] }, { xs[v],ys[v] }), orderRegion(v);
}

inline Point getPos(const int x, const int y) {
    if (!by_x[x].empty()) {
        int fx = lower_bound(by_x[x].begin(), by_x[x].end(), make_pair(y, 0)) - by_x[x].begin();
        if (fx < by_x[x].size()) {
            fx = by_x[x][fx].s;
            if (ys[fx] == y)
                return { fx, 0 };
            int lfx = upper_bound(by_x[x].begin(), by_x[x].end(), make_pair(y, 0)) - by_x[x].begin();
            if (lfx) {
                lfx = by_x[x][lfx - 1].s;
                if (ys[lfx] <= y) {
                    if (ord[lfx] > ord[fx])
                        swap(lfx, fx);
                    if (ord[lfx] == 1 && ord[fx] == p)
                        return { fx, abs(ys[fx] - y) };
                    else if (ord[fx] == ord[lfx] + 1)
                        return { lfx, abs(ys[lfx] - y) };
                }
            }
        }
    }
    if (!by_y[y].empty()) {
        int fy = lower_bound(by_y[y].begin(), by_y[y].end(), make_pair(x, 0)) - by_y[y].begin();
        if (fy < by_y[y].size()) {
            fy = by_y[y][fy].s;
            if (xs[fy] == x)
                return { fy, 0 };
            int lfy = upper_bound(by_y[y].begin(), by_y[y].end(), make_pair(x, 0)) - by_y[y].begin();
            if (lfy) {
                lfy = by_y[y][lfy - 1].s;
                if (xs[lfy] <= x) {
                    if (ord[lfy] > ord[fy])
                        swap(lfy, fy);
                    if (ord[fy] == p && ord[lfy] == 1)
                        return { fy, abs(xs[fy] - x) };
                    else if (ord[fy] == ord[lfy] + 1)
                        return { lfy, abs(xs[lfy] - x) };
                }
            }
        }
    }
    assert(false);
    return {};
}

int diff[maxp];
inline void add(const int a, const int b) {
    ++diff[a], --diff[b + 1];
}

inline void inputCows() {
    int x1, y1, x2, y2;
    while (n--) {
        cin >> x1 >> y1 >> x2 >> y2;
        Point l1 = getPos(x1, y1);
        Point l2 = getPos(x2, y2);
        if (ord[l1.lst] > ord[l2.lst])
            swap(l1, l2);
        const ll disa = l2.W() - l1.W();
        const ll disb = dis[p + 1] - disa;
        if (disa < disb)
            add(ord[l1.nxtPost()], ord[l2.lstPost()]);
        else add(1, ord[l1.lstPost()]), add(ord[l2.nxtPost()], p);
        #ifdef DEBUG
        int ps[10] = {};
        for (int i = 1;i <= p;++i) { ps[i] = diff[i], ps[i] += ps[i - 1];cout << ps[i] << ' '; };cout << '\n';
        #endif
    }
}

inline void mergeDiff() {
    for (int i = 2; i <= p; ++i)
        diff[i] += diff[i - 1];
}

inline void output() {
    for (int i = 1; i <= p; ++i)
        cout << diff[ord[i]] << '\n';
}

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
    inputPosts();
    connectRegion();
    orderRegion();
    dis[p + 1] = dis[p] + dist({ xs[ords[p]],ys[ords[p]] }, { xs[ords[1]],ys[ords[1]] });
    if (debug) outArr(ords, p);
    inputCows();
    mergeDiff();
    output();

    #ifndef TEST
    while (true);
    #endif

    return 0;
}