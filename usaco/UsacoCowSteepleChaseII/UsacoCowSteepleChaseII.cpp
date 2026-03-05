#include <iostream>
#include <vector>
#include <set>
#include <algorithm>
#include <unordered_map>
#include <cmath>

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

typedef long long ll;

using namespace std;

#ifdef DEBUG
constexpr bool debug = true;
#else
constexpr bool debug = false;
#endif

constexpr int maxn = 100010;

constexpr double diff = 0.00000001;
// constexpr double diff = 0;
inline double myRound(const double x) {
    if (ceil(x) - x <= diff)
        return ceil(x);
    else if (x - floor(x) <= diff)
        return floor(x);
    return x;
}

class Point {
public:
    ll x, y;
};

class Segment {
public:
    int id;
    Point st, ed;
    double g;
    inline void input(const int id) {
        this->id = id;
        cin >> st.x >> st.y >> ed.x >> ed.y;
        // st.x *= 24, st.y *= 24, ed.x *= 24, ed.y *= 24;
        if (ed.y < st.y)
            swap(st, ed);
        if (ed.y != st.y)
            g = myRound((ed.x - st.x) / double(ed.y - st.y));
        else g = 100000000000000;
    }
    constexpr bool operator<(const Segment &oth) const {
        return st.y >= oth.st.y ? (st.x < oth.st.x + oth.g * (st.y - oth.st.y))
            : (st.x + g * (oth.st.y - st.y) < oth.st.x);
    }
}segs[maxn];

int n, n_y;
int ys[maxn << 1];
vector<pair<bool, Segment>> sameY[maxn << 1];
unordered_map<int, int> zip;
int unzip[maxn << 1];

inline void input() {
    cin >> n;
    for (int i = 1; i <= n; ++i)
        segs[i].input(i),
        ys[++n_y] = segs[i].st.y,
        ys[++n_y] = segs[i].ed.y;
}

inline void discretize() {
    sort(ys + 1, ys + n_y + 1);
    n_y = unique(ys + 1, ys + n_y + 1) - ys - 1;
    for (int i = 1; i <= n_y; ++i)
        zip[ys[i]] = i, unzip[i] = ys[i];
}

inline void categorizeSegs() {
    for (int i = 1; i <= n; ++i)
        sameY[zip[segs[i].st.y]].push_back({ 0, segs[i] });
    for (int i = 1; i <= n; ++i)
        sameY[zip[segs[i].ed.y]].push_back({ 1, segs[i] });
}

constexpr bool range(const double a, const double b, const double c){
    return (a <= b || a < b + b * diff) && (b <= c || b < c + c * diff);
    // return a <= b && b <= c;
}

inline bool intersect(const Segment a, const Segment b) {
    if (a.st.y == a.ed.y) {
        if (b.st.x == b.ed.x)
            return range(a.st.x, b.st.x, a.ed.x);
        const double g = (b.ed.y - b.st.y) / (b.ed.x - b.st.x);
        const double x = g * a.st.y + (b.st.x - g * b.st.y);
        return range(a.st.x, x, a.ed.x);
    }
    
    const ll y = (b.ed.x - a.ed.x);

    const double aa = max(a.st.y, b.st.y) * (a.g - b.g) - a.g * a.ed.y + b.g * b.ed.y;
    const double cc = min(a.ed.y, b.ed.y) * (a.g - b.g) - a.g * a.ed.y + b.g * b.ed.y;
    if (a.g >= b.g)
        return range(aa, y, cc);
    else return range(cc, y, aa);
}

set<Segment> st;
int inter[maxn];
inline void solve() {
    for (int i_ys = 1; i_ys <= n_y; ++i_ys) {
        const int unzipped_y = ys[i_ys];
        const int zipped_y = i_ys;
        for (auto p : sameY[zipped_y]) {
            const auto &id = p.first;
            const auto &seg = p.second;
            if (!id) {
                if (st.size()) {
                    const Segment l = *--st.upper_bound(seg);
                    const Segment r = *st.lower_bound(seg);
                    if (intersect(seg, l))
                        ++inter[seg.id], ++inter[l.id];
                    if (l.id != r.id && (st.lower_bound(seg) != st.end() && intersect(seg, r)))
                        ++inter[seg.id], ++inter[r.id];
                }
                st.insert(seg);
            } else {
                st.erase(seg);
            }
        }
    }
}

inline void output() {
    for (int i = 1; i <= n; ++i)
        if (inter[i] > 1) {
            cout << i;
            return;
        }
    for (int i = 1; i <= n; ++i)
        if (inter[i]) {
            cout << i << '\n';
            return;
        }
    cout << "never find out!";
}

int main() {
    #ifdef FIO
    constexpr char *READ_FILE_NAME = "cowjump.in";
    constexpr char *WRITE_FILE_NAME = "cowjump.out";
    FILE *READ_FILE = freopen(READ_FILE_NAME, "r", stdin);
    FILE *WRITE_FILE = freopen(WRITE_FILE_NAME, "w", stdout);
    #endif
    
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    input();
    discretize();
    categorizeSegs();
    solve();
    output();

    #ifndef TEST
    while (true);
    #endif

    return 0;
}