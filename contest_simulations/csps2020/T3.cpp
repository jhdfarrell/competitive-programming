#include <iostream>
#include <cstdio>
#include <vector>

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

constexpr int maxn = 100010, mod = 998244353;

void read(int &rtn) {
    char c;
    rtn = 0;
    do c = getchar();
    while (c < '0' || c > '9');
    while (c >= '0' && c <= '9')
        rtn = (rtn << 3) + (rtn << 1) + c - 48, c = getchar();
}

int pow(const int x, const int exp) {
    if (!exp) return 1;
    return (ll)pow((ll)x * x % mod, exp >> 1) * ((exp & 1) ? x : 1) % mod;
}
int findRev(const int x) {
    return pow(x, mod - 2);
}

int n, m, q, arr[maxn], final[maxn];
struct Func {
    int opt, x, y;
    vector<int> subs;
} funcs[maxn];

int input() {
    read(n);
    for (int i = 1; i <= n; ++i)
        read(arr[i]);

    int bsum = 0, sumc = 0;
    read(m);
    for (int i = 1; i <= m; ++i) {
        read(funcs[i].opt);
        switch (funcs[i].opt) {
        case 1:
            bsum |= 1;
            read(funcs[i].x), read(funcs[i].y);
            break;
        case 2:
            bsum |= 2;
            read(funcs[i].x);
            break;
        case 3:
            read(funcs[i].x);
            funcs[i].y = -1;
            sumc += funcs[i].x;
            for (int j = 0, inp; j < funcs[i].x; ++j)
                read(inp), funcs[i].subs.push_back(inp);
            break;
        }
    }

    return !sumc ? 0 : bsum;
}

int dfs(const int x) {
    if (funcs[x].opt == 2)
        return funcs[x].y = funcs[x].x;
    if (funcs[x].y != -1)
        return funcs[x].y;
    int prod = 1;
    for (int i = 0; i < funcs[x].x; ++i)
        prod = (ll)prod * dfs(funcs[x].subs[i]) % mod;
    return funcs[x].y = prod;
}
void compound() {
    for (int i = 1; i <= m; ++i)
        dfs(i);
}

int tot_clear_ind, clear_inds[maxn];
int tot_prod, prod[maxn];
void act(const int x) {
    if (funcs[x].opt == 1) {
        if (clear_inds[funcs[x].x] < tot_clear_ind) {
            arr[funcs[x].x] = 0;
            prod[funcs[x].x] = findRev(tot_prod);
            clear_inds[funcs[x].x] = tot_clear_ind;
        }
        arr[funcs[x].x] = (ll)arr[funcs[x].x] * ((ll)tot_prod * prod[funcs[x].x] % mod) % mod;
        prod[funcs[x].x] = findRev(tot_prod);
        arr[funcs[x].x] = (arr[funcs[x].x] + funcs[x].y) % mod;
    } else if (funcs[x].opt == 2) {
        if (funcs[x].x) {
            tot_prod = (ll)tot_prod * funcs[x].x % mod;
            if (!tot_prod)
                ++tot_clear_ind, tot_prod = 1;
        } else ++tot_clear_ind, tot_prod = 1;
    } else {
        if (funcs[x].y != -1)
            if (funcs[x].y) {
                tot_prod = (ll)tot_prod * funcs[x].y % mod;
                if (!tot_prod)
                    ++tot_clear_ind, tot_prod = 1;
            } else ++tot_clear_ind, tot_prod = 1;
        else
            for (int i = 0; i < funcs[x].x; ++i)
                act(funcs[x].subs[i]);
    }
}
void bruteForce() {
    int Q, x;
    read(Q);
    
    tot_clear_ind = 0, tot_prod = 1;
    for (int i = 1; i <= n; ++i)
        prod[i] = 1;
    while (Q--) {
        read(x);
        act(x);
    }
    
    for (int i = 1; i <= n; ++i) {
        if (clear_inds[i] < tot_clear_ind) {
            putchar('0');
            if (i != n)
                putchar(' ');
            continue;
        }
        arr[i] = (ll)arr[i] * ((ll)tot_prod * prod[i] % mod) % mod;
        if (i != n)
            printf("%d ", arr[i]);
        else printf("%d", arr[i]);
    }
}

int main() {
    // type in your program here
    // freopen("call/call3.in", "r", stdin);
    if (input() == 2)
        compound();
    bruteForce();
    
    #ifndef TEST
    while (true);
    #endif

    return 0;
}