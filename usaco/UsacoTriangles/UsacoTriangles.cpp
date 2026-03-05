#include <iostream>
#include <vector>
#include <algorithm>

#ifdef ONLINE_JUDGE
#define TEST
#else
#define TEST
#endif

#ifdef TEST
#define FIO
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

constexpr int maxn = 100010;
constexpr int maxxy = 20020;
constexpr int half_maxxy = 10010;
constexpr int mod = 1000000007;

class Line {
private:
    int sz;
    vector<int> pts, pre_sum, suf_sum;
public:
    friend class Map;
    Line() {
        pts.push_back(0x80000000);
        pts.push_back(0x7fffffff);
    }
    inline void addPos(const int pos) {
        pts.push_back(pos);
    }
    inline void init() {
        sort(pts.begin(), pts.end());
        
        pre_sum.resize(pts.size());
        suf_sum.resize(pts.size());
        sz = pts.size() - 2;

        pre_sum[0] = suf_sum[sz + 1] = 0;
        for (int i = 1; i <= sz; ++i)
            pre_sum[i] = pre_sum[i - 1] + pts[i];
        for (int i = sz; i; --i)
            suf_sum[i] = suf_sum[i + 1] + maxxy - pts[i];
    }
    inline int distSumByPoint(const int pos) {
        const int id = lower_bound(pts.begin(), pts.end(), pos) - pts.begin();
        return ((ll)pre_sum[sz] - pre_sum[id]
            + suf_sum[1] - suf_sum[id]
            - (ll)pos * (sz - id)
            - (ll)(maxxy - pos) * (id - 1)
            ) % mod;
    }
};

class Map {
private:
    Line xAxes[maxxy], yAxes[maxxy];
public:
    inline void addPoint(const int x, const int y) {
        xAxes[x + half_maxxy].addPos(y);
        yAxes[y + half_maxxy].addPos(x);
    }
    inline void init() {
        for (int i = 0; i < maxxy; ++i)
            xAxes[i].init(), yAxes[i].init();
    }
    inline int calcContribution(const int x, const int y) {
        if (debug)
            cout << x << ',' << y << ' ' << xAxes[x + half_maxxy].distSumByPoint(y) << ',' << yAxes[y + half_maxxy].distSumByPoint(x) << '\n';
        return (ll)xAxes[x + half_maxxy].distSumByPoint(y) * yAxes[y + half_maxxy].distSumByPoint(x) % mod;
    }
}mp;

int n, xs[maxn], ys[maxn];

inline void input() {
    cin >> n;
    for (int i = 1; i <= n; ++i) {
        cin >> xs[i] >> ys[i];
        mp.addPoint(xs[i], ys[i]);
    }
    mp.init();
}

inline int solve() {
    int ans = 0;
    for (int i = 1; i <= n; ++i)
        ans = ((ll)ans + mp.calcContribution(xs[i], ys[i])) % mod;
    return ans;
}

int main() {
    #ifdef FIO
    constexpr char *READ_FILE_NAME = "triangles.in";
    constexpr char *WRITE_FILE_NAME = "triangles.out";
    FILE *READ_FILE = freopen(READ_FILE_NAME, "r", stdin);
    FILE *WRITE_FILE = freopen(WRITE_FILE_NAME, "w", stdout);
    #endif

    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    input();
    cout << solve();

    #ifndef TEST
    while (true);
    #endif

    return 0;
}