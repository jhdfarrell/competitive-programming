#include <iostream>
#include <algorithm>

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

constexpr int maxn = 50010;

struct Cow {
    int x, w, d;
    inline void input() {
        cin >> w >> x >> d;
    }
    static constexpr bool lessX(const Cow &a, const Cow &b);
}cows[maxn];

constexpr bool Cow::lessX(const Cow &a, const Cow &b) {
    return a.x < b.x;
}

int n, l;

inline void input() {
    cin >> n >> l;
    for (int i = 1; i <= n; ++i)
        cows[i].input();
}

int lTouch = 0, rTouch = 0;
int lTouches[maxn], rTouches[maxn];
Cow *ls[maxn], *rs[maxn];
inline void categorize() {
    sort(cows + 1, cows + n + 1, Cow::lessX);
    
    for (int i = 1; i <= n; ++i)
        ls[i] = rs[n - i + 1] = &cows[i];
    
    for (int i = 1; i <= n; ++i)
        if (cows[i].d == -1)
            lTouches[++lTouch] = cows[i].x;
    for (int i = n; i >= 1; --i)
        if (cows[i].d == 1)
            rTouches[++rTouch] = l - cows[i].x;
}

inline int solveT() {
    int sum_w = 0;
    for (int i = 1; i <= n; ++i)
        sum_w += cows[i].w;

    int cur_t = 1;
    for (int lTouched = 0, rTouched = 0, cur_sum_w = 0; cur_sum_w << 1 < sum_w; ++cur_t) {
        while (lTouches[++lTouched] <= cur_t && lTouched <= lTouch)
            cur_sum_w += ls[lTouched]->w;
        --lTouched;
        
        while (rTouches[++rTouched] <= cur_t && rTouched <= rTouch)
            cur_sum_w += rs[rTouched]->w;
        --rTouched;
    }
    return cur_t - 1;
}

inline ll solveMeet(const int T) {
    ll rtn = 0;
    for (int i = 1, lt = 0, rt = 0; i <= n; ++i) {
        if (cows[i].d == -1) {
            ++lt;
            continue;
        }
        do ++rt; while (rt <= lTouch && lTouches[rt] - cows[i].x <= T);
        --rt;
        rtn += rt - lt;
    }
    return rtn;
}

int main() {
    #ifdef FIO
    constexpr char *READ_FILE_NAME = "meetings.in";
    constexpr char *WRITE_FILE_NAME = "meetings.out";
    FILE *READ_FILE = freopen(READ_FILE_NAME, "r", stdin);
    FILE *WRITE_FILE = freopen(WRITE_FILE_NAME, "w", stdout);
    #endif

    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    input();
    categorize();
    const int T = solveT();
    cout << solveMeet(T << 1);

    #ifndef TEST
    while (true);
    #endif

    return 0;
}