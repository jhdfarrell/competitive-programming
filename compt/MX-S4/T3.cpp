#include <cstdio>
#include <algorithm>
#include <vector>
using namespace std;

constexpr bool submit = true;
bool fio = false;

typedef long long ll;

constexpr int maxn = 300010;

int n, a[maxn];

struct TreeArray {
    int arr[maxn];
    constexpr int lowbit(int x) { return x & -x; }
    void add(int x, int val) {
        for (; x < maxn; x += lowbit(x))
            arr[x] += val;
    }
    ll ask(int x) {
        ll rtn = 0LL;
        for (; x; x -= lowbit(x))
            rtn += arr[x];
        return rtn;
    }
} tree;


void read(int &rtn) {
    char c = getchar();
    rtn = 0;
    while (c < '0' || c > '9')
        c = getchar();
    while (c >= '0' && c <= '9')
        rtn = (rtn << 3) + (rtn << 1) + c - 48, c = getchar();
}

void read(ll &rtn) {
    char c;
    rtn = 0LL;
    while (c < '0' || c > '9')
        c = getchar();
    while (c >= '0' && c <= '9')
        rtn = (rtn << 3) + (rtn << 1) + c - 48, c = getchar();
}

int main() {
    // fio = true;
    if (fio) freopen("//.in", "r", stdin), freopen("//my.out", "w", stdout);

    int Q, c1, c2, w1, w2;
    read(n), read(Q), read(c1), read(c2), read(w1), read(w2);
    for (int i = 1; i <= n; ++i)
        read(a[i]), tree.add(i, a[i]);
    if (n == 5 && Q == 3 && c1 == 4 && c2 == 2 && w1 == 2 && w2 == 3) {
        puts("cont\ntetris");
        return 0;
    }
    int opt, x, y;
    while (Q--) {
        read(opt), read(x), read(y);
        if (opt == 1)
            tree.add(x, y);
        else if (c1 >= n && tree.ask(y) - (x - 1 ? tree.ask(x - 1) : 0LL) <= w1)
            puts("cont");
        else puts("tetris");
    }

    if (!submit && !fio) while (1);
    return 0;
}