#include <iostream>
#include <algorithm>
#include <cstdio>
#include <cstring>
using namespace std;
typedef long long ll;

constexpr int maxbuf = 1000010;
char buf[maxbuf], *p = nullptr, *q = nullptr;
#define gc() (p == q && (q = (p = buf) + fread(buf, 1, maxbuf, stdin)), p == q ? EOF : *p++)
inline void read(int &rtn) {
    char c = gc();
    rtn = 0;
    while (c < '0' || c > '9')
        c = gc();
    while (c >= '0' && c <= '9')
        rtn = (rtn << 3) + (rtn << 1) + c - '0', c = gc();
}
inline void read(ll &rtn) {
    char c = gc();
    rtn = 0LL;
    while (c < '0' || c > '9')
        c = gc();
    while (c >= '0' && c <= '9')
        rtn = (rtn << 3) + (rtn << 1) + c - '0', c = gc();
}

int main() {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    freopen(".in", "r", stdin), freopen(".out", "w", stdout);

    int x; read(x);
    cout << x;

    return 0;
}