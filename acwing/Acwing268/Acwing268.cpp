// #include <iostream>
#include <cstdio>
#include <cstring>
#include <algorithm>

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

constexpr int maxn = 300010, inf = 1000000000;
constexpr ll superinf = 1000000000000000000LL;

class TreeArray {
private:
    int mk[maxn];
    ll arr[maxn];
    constexpr int lowbit(const int x) { return x & -x; }
public:
    int sz;
    void add(int x, const int d, const int time) {
        for (; x <= sz; x += lowbit(x)) {
            if (mk[x] != time) arr[x] = 0, mk[x] = time;
            arr[x] = min(arr[x] + d, superinf);
        }
    }
    int query(int x, const int time) {
        ll rtn = 0;
        for (; x; x -= lowbit(x)) {
            if (mk[x] != time) continue;
            rtn = min(rtn + arr[x], superinf);
            if (rtn >= inf)
                break;
        }
        return min(rtn, (ll)inf);
    }
} tree;

void read(int &rtn) {
    rtn = 0;
    char c = getchar();
    while (c < '0' || c > '9')
        c = getchar();
    while (c >= '0' && c <= '9')
        rtn = (rtn << 3) + (rtn << 1) + c - '0', c = getchar();
}
void write(const int x) {
    if (x < 10) putchar(x + '0');
    else write(x / 10), putchar(x % 10 + '0');
}

int N, M, ans[maxn];
struct Country { int ind, need; } countries[maxn], tmpl[maxn], tmpr[maxn];
struct { int l, r, num; } rains[maxn];
struct Station { static int cnt; int stat, next; } stations_pool[maxn];
int Station::cnt = 0;
int stat_by_count[maxn];
void add(const int country, const int stat) {
    stations_pool[++Station::cnt] = { stat, stat_by_count[country] };
    stat_by_count[country] = Station::cnt;
}

void input() {
    int n_station;
    read(N), read(n_station);
    tree.sz = n_station;
    for (int i = 1, inp; i <= n_station; ++i) {
        read(inp);
        add(inp, i);
    }
    for (int i = 1; i <= N; ++i)
        countries[i].ind = i, read(countries[i].need);
    read(M);
    for (int i = 1; i <= M; ++i)
        read(rains[i].l), read(rains[i].r), read(rains[i].num);
}

void output() {
    for (int i = 1; i <= N; ++i)
        if (ans[i]) write(ans[i]), puts("");
        else puts("NIE");
}

int cnt_solve = 0;
void solve(const int l, const int r, const int lc, const int rc) {
    if (lc > rc) return;
    ++cnt_solve;
    
    const int mid = l + r >> 1;
    for (int i = l; i <= mid; ++i) {
        if (rains[i].l <= rains[i].r) {
            tree.add(rains[i].l, rains[i].num, cnt_solve);
            tree.add(rains[i].r + 1, -rains[i].num, cnt_solve);
        } else {
            tree.add(1, rains[i].num, cnt_solve);
            tree.add(rains[i].l, rains[i].num, cnt_solve);
            tree.add(rains[i].r + 1, -rains[i].num, cnt_solve);
        }
    }

    int pl = 0, pr = 0;
    for (int i = lc; i <= rc; ++i) {
        int sum = 0;
        for (int stat_node = stat_by_count[countries[i].ind]; stat_node; stat_node = stations_pool[stat_node].next) {
            const int stat = stations_pool[stat_node].stat;
            sum += tree.query(stat, cnt_solve);
            if (sum >= countries[i].need)
                break;
        }
        if (sum >= countries[i].need)
            tmpl[++pl] = countries[i], ans[countries[i].ind] = mid;
        else tmpr[++pr] = countries[i], tmpr[pr].need -= sum;
    }
    if (pl) memcpy(countries + lc, tmpl + 1, pl << 3);
    if (pr) memcpy(countries + lc + pl, tmpr + 1, pr << 3);

    if (l != r) {
        solve(l, mid, lc, lc + pl - 1);
        solve(mid + 1, r, rc - pr + 1, rc);
    }
}

int main() {
    // #ifdef TEST
    // ios::sync_with_stdio(false);
    // cin.tie(0), cout.tie(0);
    // #endif

    // type in your program here
    input();
    solve(1, M, 1, N);
    output();

    #ifndef TEST
    while (true);
    #endif

    return 0;
}