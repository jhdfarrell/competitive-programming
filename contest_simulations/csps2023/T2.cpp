#include <iostream>
#include <vector>
using namespace std;

#define TEST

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

constexpr int maxn = 2000010, maxc = 26;

int top, str[maxn], stk[maxn], jump_min[maxn], jump_max[maxn], cont[maxn];

constexpr ll countSub(int ln) { return ll(1 + ln) * ln >> 1; }

int n;
ll ans;

void runStack(int beg) {
    cont[beg] = 0;
    int j = beg;
    while (j + 1 < n && str[j + 1] != str[beg])
        j = jump_min[j + 1];
    if (j + 1 >= n) {
        jump_min[beg] = jump_max[beg] = n;
        return;
    }
    jump_min[beg] = jump_max[beg] = ++j, ++cont[beg];
    while (jump_max[j + 1] < n) {
        cont[beg] += cont[j + 1];
        j = jump_max[j + 1];
        jump_max[beg] = j;
    }
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    #else
    ios::sync_with_stdio(1);
    #endif
    // freopen("./game/game4.in", "r", stdin);

    char c;
    read(n);
    do c = getchar();
    while (c < 'a' || c > 'z');
    for (int i = 0; i < n; ++i) {
        str[i] = c;
        if (i < n - 1)
            c = getchar();
    }
    
    ans = 0LL;
    jump_min[n] = jump_max[n] = n;
    for (int i = n - 1; ~i; --i)
        runStack(i), ans += cont[i];
    printf("%lld", ans);

    #ifndef TEST
    while (1);
    #endif
    return 0;
}