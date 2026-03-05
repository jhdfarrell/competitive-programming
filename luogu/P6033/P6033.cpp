#include <iostream>
#include <cstring>

#ifdef ONLINE_JUDGE
#define TEST
#endif

#ifndef TEST
#define DEBUG
#endif

typedef unsigned long long ull;

using namespace std;

#ifdef DEBUG
constexpr bool debug = true;
#else
constexpr bool debug = false;
#endif

constexpr int maxn = 10000005;
constexpr int maxx = 100005;

int n, fruits[maxn];
ull new_fruits[maxn];
int bowl[maxx];

inline int read() {
    #define valid(x) ((x)>='0'&&(x)<='9')
    char c;
    int rtn = 0;
    do c = getchar();
    while (!valid(c));
    while (valid(c))
        rtn = (rtn << 3) + (rtn << 1) + c - '0',
        c = getchar();
    return rtn;
}

int main() {
    // type in your program here
    memset(fruits, 0x3f, sizeof(fruits));
    memset(new_fruits, 0x3f, sizeof(new_fruits));

    n = read();
    for (int i = 1; i <= n; ++i)
        fruits[i] = read();
    
    for (int i = 1; i <= n; ++i)
        ++bowl[fruits[i]];
    for (int i = 0, cnt = 0; i < maxx && cnt < n; ++i)
        while (bowl[i])
            fruits[++cnt] = i, --bowl[i];

    ull ans = 0;
    for (int i = 1, pf = 1, pnf = 1; i < n; ++i) {
        ull x, y;
        if (fruits[pf] < new_fruits[pnf] && pf <= n)
            x = fruits[pf++];
        else x = new_fruits[pnf++];
        if (fruits[pf] < new_fruits[pnf] && pf <= n)
            y = fruits[pf++];
        else y = new_fruits[pnf++];
        ans += new_fruits[i] = x + y;
    }
    cout << ans;

    #ifndef TEST
    while (true);
    #endif

    return 0;
}