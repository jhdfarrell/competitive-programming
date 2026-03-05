#include <iostream>
#include <cstring>
#include <algorithm>
using namespace std;
typedef long long ll;

inline void read(int &rtn) {
    char c = getchar();
    rtn = 0;
    while (c < '0' || c > '9')
        c = getchar();
    while (c >= '0' && c <= '9')
        rtn = (rtn << 3) + (rtn << 1) + c - '0', c = getchar();
}
inline void read(ll &rtn) {
    char c = getchar();
    rtn = 0LL;
    while (c < '0' || c > '9')
        c = getchar();
    while (c >= '0' && c <= '9')
        rtn = (rtn << 3LL) + (rtn << 1LL) + c - '0', c = getchar();
}

int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    #endif
    
    return 0;
}