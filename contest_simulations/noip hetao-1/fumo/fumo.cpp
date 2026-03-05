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

constexpr int maxn = 500010;

int cst[maxn], tpe[maxn], lst[maxn];

int main() {
    #ifdef SUBMIT
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    const string filename = "fumo";
    freopen((filename + string(".in")).c_str(), "r", stdin);
    freopen((filename + string(".my")).c_str(), "w", stdout);
    #else
    ios::sync_with_stdio(1);
    #endif

    int n; cin >> n;
    fa(i, 1, n) cin >> cst[i];
    fa(i, 1, n) {
        cin >> tpe[i];
        lst[tpe[i]] = max(i, lst[tpe[i]]);
    }
    int mn = 0x3f3f3f3f;
    ll ans = 0LL;
    fa(i, 1, n) {
        mn = min(cst[i], mn);
        if (i == lst[tpe[i]]) {
            ans += mn;
        }
    }
    cout << ans;

    return 0;
}