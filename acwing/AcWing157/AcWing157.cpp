#include <cstdio>
#include <cstring>
#include <vector>
#include <algorithm>
#define reg register

using namespace std;

typedef unsigned int ui;

constexpr int maxn = 3010;
constexpr int M = 1000000007;

struct Node {
    int l, r, hs;
    inline bool operator<(const Node &oth) const {
        return hs < oth.hs;
    }
};

int a1[maxn], a2[maxn], tmp[maxn];

int solve(int l, int r, int a[]) {
    if (l > r)
        return 0;
    vector<Node> vec;
    for (reg int i = l, lst = l, cur = 0; i <= r; ++i) {
        cur += a[i];
        if (!cur) {
            vec.push_back(Node({ lst + 1, i - 1, solve(lst + 1, i - 1, a) }));
            lst = i + 1;
        }
    }
    sort(vec.begin(), vec.end());
    for (reg int i = 0, cnt = 0; i < vec.size(); ++i) {
        // printf("%d,%d,%d ", vec[i].l, vec[i].r, vec[i].hs);
        tmp[++cnt] = 0;
        for (reg int j = vec[i].l; j <= vec[i].r; ++j)
            tmp[++cnt] = a[j];
        tmp[++cnt] = 1;
    }
    // putchar('\n');
    reg int hs = 0;
    for (reg int i = l, cnt = 0; i <= r; ++i) {
        a[i] = tmp[++cnt];
        hs = (((ui)hs << 1) + (ui)hs + (tmp[cnt] == 1 ? 2 : 1)) % M;
    }
    return hs;
}

int main() {
    reg int T, n;
    reg char c;
    scanf("%d", &T);
    for (; T--; ) {
        memset(a1, 0, sizeof(a1));
        for (c = getchar(); c != '0' && c != '1'; c = getchar());
        for (n = 1; c == '0' || c == '1'; ++n, c = getchar())
            a1[n] = (c == '1' ? 1 : -1);
        solve(1, --n, a1);
        
        memset(a2, 0, sizeof(a2));
        for (c = getchar(); c != '0' && c != '1'; c = getchar());
        for (n = 1; c == '0' || c == '1'; ++n, c = getchar())
            a2[n] = (c == '1' ? 1 : -1);
        solve(1, --n, a2);

        if (memcmp(a1, a2, sizeof(a1)))
            puts("different");
        else puts("same");
    }

#ifndef ONLINE_JUDGE
    while (1);
#endif
    return 0;
}