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

constexpr int maxn = 500000, ext = 10;

bool app[maxn + ext];
int bucket_reg[maxn + ext], bucket_rev[maxn + ext], app_a[maxn + ext];

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif
    
    // type in your program here
    int n, k, ans_oth, ans;
    
    cin >> n >> k;
    ans_oth = n - k;
    for (int i = 1, x; i <= k; ++i) {
        cin >> x;
        app[x] = true, app_a[x] = i;
    }
    for (int i = 1, x; i <= k; ++i) {
        cin >> x;
        if (!app[x])
            --ans_oth;
        if (app_a[x])
            ++bucket_reg[((i - app_a[x]) % k + k) % k],
            ++bucket_rev[((n - i - app_a[x]) % k + k) % k];
    }
    
    ans = 0;
    for (int i = 0; i < n; ++i)
        ans = max(max(bucket_reg[i], bucket_rev[i]), ans);
    cout << ans_oth + ans << '\n';

    #ifndef TEST
    while (true);
    #endif

    return 0;
}