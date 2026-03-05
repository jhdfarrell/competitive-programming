#include <cstdio>
#include <cstdlib>
#include <ctime>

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
typedef unsigned long long ull;

using namespace std;

#ifdef DEBUG
constexpr bool debug = true;
#else
constexpr bool debug = false;
#endif

constexpr int maxn = 500010;

ull val[maxn], g[maxn], r[maxn];

void read(int &rtn) {
    char c = getchar();
    rtn = 0;
    while (c < '0' || c > '9')
        c = getchar();
    while (c >= '0' && c <= '9')
        rtn = (rtn << 3) + (rtn << 1) + c - 48, c = getchar();
}

int main() {
    // type in your program here
    int n, m, u, v;
    ull sum_val = 0ULL, sum_r = 0ULL;
    read(n), read(m);
    srand(time(NULL));
    for (int i = 1; i <= n; ++i)
        sum_val += val[i] = ((ull)rand() * rand() + rand()) % ((ull)rand() * rand()) / rand() ^ ((ll)rand() * rand());
    while (m--) {
        read(u), read(v);
        g[v] += val[u], r[v] += val[u], sum_r += val[u];
    }
    int q, t;
    read(q);
    while (q--) {
        read(t);
        if (t & 1) read(u), read(v);
        else read(v);
        if (t == 1) {
            sum_r -= val[u];
            r[v] -= val[u];
        } else if (t == 2) {
            sum_r -= r[v];
            r[v] = 0ULL;
        } else if (t == 3) {
            sum_r += val[u];
            r[v] += val[u];
        } else {
            sum_r += g[v] - r[v];
            r[v] = g[v];
        }
        if (sum_r == sum_val)
            puts("YES");
        else puts("NO");
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}