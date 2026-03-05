#include <cstdio>
#include <algorithm>
#define reg register
#define SUBMIT

typedef unsigned long long ull;

constexpr int maxn = 10010;
constexpr int maxp = 1240;
constexpr ull mod = 998244353;

inline int read() {
    reg int rtn = 0;
    reg char c;
    for(c=getchar(); c < '0' || c > '9'; c=getchar());
    for (; c >= '0' && c <= '9'; c = getchar())
        rtn = (rtn << 3) + (rtn << 1) + c - 48;
    return rtn;
}

int pr[maxp], vis[maxn];
int fac[maxp][maxn], cap[maxp];
int sheet[maxn][maxp];
int vs[maxn];

int main() {
    reg int cp = 0;
    for (reg int i = 2; i < maxn; ++i) {
        if (!vis[i]) {
            pr[++cp] = i;
        }
        for (reg int j = 1; j <= cp && pr[j] * i < maxn; ++j) {
            vis[i * pr[j]] = 1;
            if (!(i % pr[j]))
                break;
        }
    }

    reg int n, m, inp;
    n = read(); m = read();
    reg int j;
    for (reg int pn = 1; pn <= n; ++pn) {
        inp = read();
        if (vs[inp]) {
            for (j = 1; j <= cp; ++j) {
                if (sheet[inp][j])
                    fac[j][++cap[j]] = sheet[inp][j];
            }
        } else {
            vs[inp] = 1;
            reg int t = inp;
            for (reg int j = 1; (t ^ 1) && j <= cp; ++j) {
                for (; !(t % pr[j]); t /= pr[j])
                    ++sheet[inp][j];
                if (sheet[inp][j])
                    fac[j][++cap[j]] = sheet[inp][j];
            }
        }
        // for (; j <= cp; ++j)
        //     fac[j][++cap[j]] = 0;
    }

    for (reg int i = 1; i <= cp; ++i) {
        if (cap[i] < n) for (reg int j = cap[i], ed = n; j; --j, --ed) {
            fac[i][ed] = fac[i][j];
            fac[i][j] = 0;
        }
        if (cap[i])
            std::sort(fac[i] + 1 + n - cap[i], fac[i] + 1 + n);
        // std::sort(fac[i] + 1, fac[i] + 1 + n);
    }
    
    reg ull ans = 1;
    for (reg int j = 1; j <= cp; ++j) {
        for (; !(m % pr[j]); ) {
            m /= pr[j];
            ++fac[j][1];
            for (reg int i = 1; i<n && fac[j][i]>fac[j][i + 1]; ++i)
                std::swap(fac[j][i], fac[j][i + 1]);
            // std::sort(fac[j] + 1, fac[j] + 1 + n);
        }
        for (reg int i = 1; i <= n; ++i) {
            // printf("%d ", fac[j][i]);
            ans = ans * (1ULL + ull(fac[j][i])) % mod;
        }
        // printf("\n");
    }

    printf("%llu", ans);

#ifndef SUBMIT
    while (1);
#endif
    
    return 0;
}