#include <iostream>

#ifndef ONLINE_JUDGE
#define ONLINE_JUDGE
#endif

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

constexpr int MAXN = 200000, EXT = 10;

int A[MAXN + EXT];

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif
    
    // type in your program here
    int n, lft; ll t, sum = 0, ans;
    cin >> n >> t;
    for (int i = 1; i <= n; ++i)
        cin >> A[i], sum += A[i];

    ans = 0, lft = n;
    while (lft) {
        const ll circles = t / sum;
        ans += circles * lft, t -= circles * sum;
        for (int i = 1; i <= n; ++i) {
            if (!A[i])
                continue;
            if (t < A[i])
                sum -= A[i], A[i] = 0, --lft;
            else t -= A[i], ++ans;
        }
    }
    cout << ans;

    #ifndef TEST
    while (true);
    #endif

    return 0;
}