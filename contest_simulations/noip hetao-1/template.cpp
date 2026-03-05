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

int main() {
    #ifdef SUBMIT
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    const string filename = "";
    freopen((filename + string(".in")).c_str(), "r", stdin);
    freopen((filename + string(".my")).c_str(), "w", stdout);
    #else
    ios::sync_with_stdio(1);
    #endif

    

    return 0;
}