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

constexpr int maxn = 200010;

struct Patch {
    int pos, taste;
    constexpr bool operator<(const Patch &oth) const {
        return pos < oth.pos;
    }
}patches[maxn];

int cows[maxn];

int K, m, n;

struct QueNode {
    int zone;
    ll val;
    constexpr bool operator<(const QueNode &oth) const {
        return val < oth.val;
    }
};

bool vis[maxn];
ll sum[maxn];
priority_queue<QueNode> que;

inline void input() {
    cin >> K >> m >> n;
    for (int i = 1; i <= K; ++i)
        cin >> patches[i].pos >> patches[i].taste;
    for (int i = 1; i <= m; ++i)
        cin >> cows[i];
    cows[++m] = 0x3fffffff;
    sort(patches + 1, patches + K + 1);
    sort(cows + 1, cows + m + 1);
}

inline void initHeap() {
    int lpos = -0x3fffffff, j = 1;
    for (int i = 1; i <= m; ++i) {
        #define jpos patches[j].pos
        #define kpos patches[k].pos
        #define fpos (((ll)jpos<<1LL)-lpos)
        
        int rpos = cows[i];
        
        ll zone_sum = 0, mx = 0;
        int k = j;
        for (; jpos < rpos && j <= K; ++j) {
            sum[i] += patches[j].taste;
            for (; kpos - fpos < rpos - kpos && kpos < rpos && k <= K; ++k)
                zone_sum += patches[k].taste;
            mx = max(zone_sum, mx);
            zone_sum -= patches[j].taste;
        }
        que.push({ i,mx });

        lpos = cows[i];
    }
}

inline void runHeap() {
    ll ans = 0;
    while (!que.empty() && n) {
        const QueNode tp = que.top(); que.pop();
        ans += tp.val;
        if (!vis[tp.zone]) {
            que.push({ tp.zone,sum[tp.zone] - tp.val });
            vis[tp.zone] = true;
        }
        --n;
    }
    cout << ans << '\n';
}

int main() {
    #ifdef FIO
    constexpr char *READ_FILE_NAME = ".in";
    constexpr char *WRITE_FILE_NAME = ".out";
    FILE *READ_FILE = freopen(READ_FILE_NAME, "r", stdin);
    FILE *WRITE_FILE = freopen(WRITE_FILE_NAME, "w", stdout);
    #endif

    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    input();
    initHeap();
    runHeap();

    #ifndef TEST
    while (true);
    #endif

    return 0;
}