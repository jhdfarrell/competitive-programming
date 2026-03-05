#include <iostream>
#include <algorithm>

#ifdef ONLINE_JUDGE
#define TEST
#else
#define TEST
#endif

typedef long long ll;

using namespace std;

constexpr int maxa = 5000000;
constexpr int tot_pr = 348514;

bool not_prime[maxa + 10];
int pr[tot_pr + 10], pr_mod4[4];

int dp[maxa];

void preprocess() {
    dp[0] = 0, dp[1] = 1;
    for (int i = 2, n_pr = 0; i <= maxa; ++i) {
        if (!not_prime[i])
            pr[++n_pr] = pr_mod4[i % 4] = i;
        for (int j = 1; j <= n_pr && i * pr[j] <= maxa; ++j) {
            not_prime[i * pr[j]] = true;
            if (!(i % pr[j]))
                break;
        }
        
        const int imod4 = i % 4;
        if (imod4)
            dp[i] = (i - pr_mod4[imod4]) / 2 + 1;
        else dp[i] = i / 2;
    }
}

void queries() {
    int T, n, inp;

    cin >> T;
    while (T--) {
        ll mn[2] = { 0x7fffffffffffffff,0x7fffffffffffffff };

        cin >> n;
        for (int i = 0; i < n; ++i) {
            cin >> inp;
            const int mn_ind = inp % 4 ? 0 : 1;
            mn[mn_ind] = min(dp[inp] / 2LL * (ll)n + i, mn[mn_ind]);
        }

        if (mn[0] < mn[1])
            cout << "Farmer John\n";
        else cout << "Farmer Nhoj\n";
    }
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    preprocess();
    queries();

    #ifndef TEST
    while (true);
    #endif

    return 0;
}