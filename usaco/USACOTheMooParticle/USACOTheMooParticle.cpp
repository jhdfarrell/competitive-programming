#include <iostream>
#include <algorithm>
#include <vector>
#include <set>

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

class UnionSet {
private:
    int fa[maxn];
public:
    inline void init(const int n) {
        for (int i = 1; i <= n; ++i)
            fa[i] = i;
    }
    int find(const int x) {
        return fa[x] == x ? x : fa[x] = find(fa[x]);
    }
    inline void merge(const int a, const int b) {
        fa[find(a)] = find(b);
    }
};

struct Point {
    int id, x, y;
    constexpr bool operator<(const Point &oth) const {
        return y < oth.y;
    }
}pts[maxn];

int n, xs[maxn];
vector<Point> byX[maxn];

inline void input() {
    cin >> n;
    for (int i = 1; i <= n; ++i) {
        cin >> pts[i].x >> pts[i].y;
        xs[i] = pts[i].x;
        pts[i].id = i;
    }
}

UnionSet st_unions;
inline void solve() {
    sort(xs + 1, xs + n + 1);
    const int n_x = unique(xs + 1, xs + n + 1) - xs - 1;
    
    for (int i = 1; i <= n; ++i)
        byX[lower_bound(xs + 1, xs + n_x + 1, pts[i].x) - xs].push_back(pts[i]);
    
    set<Point> st_pts;
    st_unions.init(n);
    for (int i = 1; i <= n_x; ++i) {
        sort(byX[i].begin(), byX[i].end());
        for (Point pt : byX[i])
            st_unions.merge(pt.id, byX[i].begin()->id);
        if (st_pts.upper_bound(*--byX[i].end()) != st_pts.begin()) {
            bool exist_less = false;
            for (auto it = st_pts.begin(); it != st_pts.end(); ) {
                const Point pt = *it;
                if (pt.y > (--byX[i].end())->y)
                    break;
                st_unions.merge(pt.id, byX[i].begin()->id);
                if (pt.y > byX[i].begin()->y) {
                    st_pts.erase(it++);
                    if (!exist_less)
                        st_pts.insert(*byX[i].begin());
                } else exist_less = true, ++it;
            }
            if (!exist_less) st_pts.insert(*byX[i].begin());
        } else st_pts.insert(*byX[i].begin());
    }

    int ans = 0;
    for (int i = 1; i <= n; ++i)
        ans += (st_unions.find(i) == i);
    cout << ans;
}

int main() {
    #ifdef FIO
    constexpr char *READ_FILE_NAME = "moop.in";
    constexpr char *WRITE_FILE_NAME = "moop.out";
    FILE *READ_FILE = freopen(READ_FILE_NAME, "r", stdin);
    FILE *WRITE_FILE = freopen(WRITE_FILE_NAME, "w", stdout);
    #endif

    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    input(); solve();

    #ifndef TEST
    while (true);
    #endif

    return 0;
}