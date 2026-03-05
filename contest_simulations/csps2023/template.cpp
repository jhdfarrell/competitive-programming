#include <cstdio>
#include <iostream>
using namespace std;

// #define TEST

typedef long long ll;

void read(int &rtn) {
    char c = getchar();
    bool rev = false;
    rtn = 0;
    while (c < '0' || c > '9')
        rev |= (c == '-'), c = getchar();
    while (c >= '0' && c <= '9')
        rtn = (rtn << 3) + (rtn << 1) + c - 48, c = getchar();
    if (rev) rtn = -rtn;
}
void read(ll &rtn) {
    char c = getchar();
    bool rev = false;
    rtn = 0LL;
    while (c < '0' || c > '9')
        rev |= (c == '-'), c = getchar();
    while (c >= '0' && c <= '9')
        rtn = (rtn << 3) + (rtn << 1) + c - 48, c = getchar();
    if (rev) rtn = -rtn;
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    #else
    ios::sync_with_stdio(1);
    #endif

    #ifndef TEST
    while (1);
    #endif
    return 0;
}