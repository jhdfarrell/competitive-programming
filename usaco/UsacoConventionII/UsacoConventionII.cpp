#include <iostream>
#include <algorithm>
#include <queue>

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

struct Cow {
    int ord, arr, dur;
    constexpr bool operator<(const Cow &oth) const {
        return ord > oth.ord;
    }
}cows[maxn];

constexpr bool cmp(const Cow &a, const Cow &b) {
    return a.arr < b.arr;
}

int n;

inline void input() {
    cin >> n;
    for (int i = 1; i <= n; ++i) {
        cin >> cows[i].arr >> cows[i].dur;
        cows[i].ord = i;
    }
    sort(cows + 1, cows + n + 1, cmp);
}

inline void simulate() {
    int ans = 0;
    priority_queue<Cow> que;

    bool eating = false;
    int exp;
    for (int i = 1; i <= n; ++i) {
        const int cur_t = cows[i].arr;
        if (eating && !(que.empty() && cur_t >= exp)) {
            que.push(cows[i]);
            while (cur_t >= exp && que.size()) {
                ans = max(ans, max(exp, que.top().arr) - que.top().arr);
                exp = max(exp, que.top().arr) + que.top().dur;
                que.pop();
            }
            if (que.empty() && cur_t >= exp)
                eating = false;
        } else exp = cur_t + cows[i].dur, eating = true;
    }
    while (que.size()) {
        ans = max(ans, exp - que.top().arr);
        exp += que.top().dur;
        que.pop();
    }
    cout << ans;
}

int main() {
    #ifdef FIO
    constexpr char *READ_FILE_NAME = "convention2.in";
    constexpr char *WRITE_FILE_NAME = "convention2.out";
    FILE *READ_FILE = freopen(READ_FILE_NAME, "r", stdin);
    FILE *WRITE_FILE = freopen(WRITE_FILE_NAME, "w", stdout);
    #endif
    
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    input();
    simulate();

    #ifndef TEST
    while (true);
    #endif

    return 0;
}