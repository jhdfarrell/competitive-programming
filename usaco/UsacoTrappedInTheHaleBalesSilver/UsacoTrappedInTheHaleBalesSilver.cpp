#include <iostream>
#include <algorithm>

#ifdef ONLINE_JUDGE
#define TEST
#else
#define TEST
#endif

#ifdef TEST
#define FIO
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

constexpr int maxn = 100010;

struct Bale {
    int s, p;
    constexpr bool operator<(const Bale &oth) const {
        return p < oth.p;
    }
}a[maxn];

int main() {
    #ifdef FIO
    constexpr char *READ_FILE_NAME = "trapped.in";
    constexpr char *WRITE_FILE_NAME = "trapped.out";
    FILE *READ_FILE = freopen(READ_FILE_NAME, "r", stdin);
    FILE *WRITE_FILE = freopen(WRITE_FILE_NAME, "w", stdout);
    #endif

    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    int n, b;

    cin >> n >> b;
    for (int i = 1; i <= n; ++i)
        cin >> a[i].s >> a[i].p;
    sort(a + 1, a + n + 1);

    const int r = upper_bound(a + 1, a + n + 1, (Bale) { 0, b }) - a, l = r - 1;
    bool blocked = false;
    for (int i = l; i; --i) {
        if (a[i].s >= a[r].p - a[i].p) {
            blocked = true;
            break;
        }
    }
    for (int i = r; i <= n && !blocked; ++i) {
        if (a[i].s >= a[i].p - a[l].p) {
            blocked = true;
            break;
        }
    }
    if (!blocked || !l || r == n + 1) {
        cout << -1;
        return 0;
    }
    int dl = l, dr = r, ans = 0x7fffffff;
    for (int dl = l; dl; --dl) {
        while (dr <= n && a[dr].s < a[dr].p - a[dl].p)
            ++dr;
        if (dr > n) break;
        ans = min(ans, max(a[dr].p - a[dl].p - a[dl].s, 0));
    }
    for (int dr = r; dr <= n; ++dr) {
        while (dl && a[dl].s < a[dr].p - a[dl].p)
            --dl;
        if (!dl) break;
        ans = min(ans, max(a[dr].p - a[dl].p - a[dr].s, 0));
    }
    cout << ans;

    #ifndef TEST
    while (true);
    #endif

    return 0;
}