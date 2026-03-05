#include <iostream>
#include <algorithm>

#ifdef ONLINE_JUDGE
#define TEST
#else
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

constexpr int maxn = 150000, ext = 10;

int n, cows[maxn + ext];
int sorted_ind[maxn + ext], by_sort[maxn + ext];
ll pref[maxn + ext], suff[maxn + ext], off[2][maxn + ext];

void input() {
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> cows[i];
}

bool cmpCowInd(const int a, const int b) {
    return cows[a] < cows[b];
}

void sortCows() {
    for (int i = 1; i <= n; ++i)
        sorted_ind[i] = i;
    sort(sorted_ind + 1, sorted_ind + n + 1, cmpCowInd);
    for (int i = 1; i <= n; ++i)
        by_sort[sorted_ind[i]] = i;
    sort(cows + 1, cows + n + 1);
}

void calc() {
    for (int i = 1; i <= n; ++i) {
        pref[i] = pref[i - 1] + (ll)cows[i] * i;
        off[0][i] = off[0][i - 1] + (ll)cows[i - 1] * i;
        off[1][i] = off[1][i - 1] + (ll)cows[i + 1] * i;
    }
    for (int i = n; i; --i)
        suff[i] = suff[i + 1] + (ll)cows[i] * i;
}

void queries() {
    int Q, i, j;
    cin >> Q;
    while (Q--) {
        cin >> i >> j;
        if (j <= cows[by_sort[i]]) {
            const int fd = lower_bound(cows + 1, cows + n + 1, j) - cows;
            cout << pref[fd - 1] + (ll)j * fd + (off[0][by_sort[i]] - off[0][fd]) + suff[by_sort[i] + 1] << '\n';
        } else {
            const int fd = upper_bound(cows + 1, cows + n + 1, j) - cows - 1;
            cout << pref[by_sort[i] - 1] + (off[1][fd - 1] - off[1][by_sort[i] - 1]) + (ll)j * fd + suff[fd + 1] << '\n';
        }
    }
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif
    
    // type in your program here
    input(); sortCows(); calc(); queries();

    #ifndef TEST
    while (true);
    #endif

    return 0;
}