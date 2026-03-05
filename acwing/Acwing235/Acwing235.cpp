#include <iostream>

// #ifndef ONLINE_JUDGE
// #define ONLINE_JUDGE
// #endif

#ifdef ONLINE_JUDGE
#define TEST
#endif
#ifndef TEST
#define DEBUG
#endif

typedef long long ll;

using namespace std;

#ifdef DEBUG
constexpr bool debug = true;
#else
constexpr bool debug = false;
#endif

constexpr int maxa = 1000, ext = 10;

bool vis[maxa + ext];
int sg[maxa + ext];

void pr_dv(const int x) {
    for (int i = 0; i <= maxa; ++i)
        vis[i] = false;
    int all = 0;
    for (int i = 1; i < x; ++i)
        if (!(x % i))
            all ^= sg[i];
    for (int i = 1; i < x; ++i) {
        if (x % i) continue;
        vis[all ^ sg[i]] = true;
    }
    for (int i = 0; i <= maxa; ++i) {
        if (!vis[i]) {
            sg[x] = i;
            return;
        }
    }
    while (true) cout << "error\n";
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here

    sg[1] = 0;
    for (int i = 2; i <= maxa; ++i) {
        pr_dv(i);
    }

    int n, a;
    while (cin >> n) {
        int ans = 0;
        while (n--) {
            cin >> a;
            ans ^= sg[a];
        }
        cout << (ans ? "freda" : "rainbow") << '\n';
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}