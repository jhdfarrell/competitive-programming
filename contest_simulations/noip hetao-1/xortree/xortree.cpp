#include <iostream>
#include <cstdio>
#include <algorithm>
#include <cstring>
#include <string>
#include <vector>
#define fa(i, a, b) for(int (i)=(a); (i)<=(b); ++(i))
#define fb(i, a, b) for(int (i)=(a); (i)>=(b); --(i))
#define emp(x) memset(x, 0, sizeof(x))
#define inEdges(u, vw, mp) for(int vw=mp.head[u]; vw; vw=mp.edges[vw].nxt)
using namespace std;

typedef long long ll;

#define SUBMIT

void read(int &rtn) {
    char c = getchar();
    bool rev = false;
    rtn = 0;
    while (c < '0' || c > '9')
        rev |= (c == '-'), c = getchar();
    while (c >= '0' && c <= '9')
        rtn = (rtn << 3) + (rtn << 1) + c - 48;
}

constexpr int maxx = (1 << 13), mod = 998244353;

int lst[maxx], nw[maxx], pool[maxx];

inline void upd(int &rtn, int off) {
    rtn += off;
    if (rtn >= mod) rtn -= mod;
    else if (rtn < 0) rtn += mod;
    if (rtn >= mod) rtn -= mod;
    else if (rtn < 0) rtn += mod;
    if (rtn < 0 || rtn >= mod)
        rtn = (rtn % mod + mod) % mod;
}

int main() {
    #ifdef SUBMIT
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    const string filename = "xortree";
    freopen((filename + string(".in")).c_str(), "r", stdin);
    freopen((filename + string(".my")).c_str(), "w", stdout);
    #else
    ios::sync_with_stdio(1);
    #endif

    int k0, q; cin >> k0 >> q;
    lst[k0] = 1; pool[k0] = 1;
    while (q--) {
        int opt, x;
        cin >> opt >> x;
        if (opt == 1) {
            emp(nw);
            for (int i = 0; i < maxx; ++i) {
                // upd(pool[i], -lst[i]);
                upd(pool[i ^ x], lst[i]);
                upd(nw[i], lst[i]);
                upd(nw[i ^ x], lst[i]);
                // upd(pool[i], lst[i]);
                upd(pool[i ^ x], lst[i]);
            }
            memcpy(lst, nw, sizeof(lst));
        } else cout << pool[x] << '\n';
    }

    return 0;
}