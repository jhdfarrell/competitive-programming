#include <iostream>
#include <cstdio>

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

constexpr int maxa = 420010;

bool dp[maxa];
int used[maxa];

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    int sum, a[7];
    while (true) {
        cin >> a[1] >> a[2] >> a[3] >> a[4] >> a[5] >> a[6];
        if (!a[1] && a[1] == a[2] && a[2] == a[3] && a[3] == a[4] && a[4] == a[5] && a[5] == a[6])
            break;
        
        sum = a[1] + (a[2] << 1) + (a[3] << 1) + a[3] + (a[4] << 2) + (a[5] << 2) + a[5] + (a[6] << 2) + (a[6] << 1);
        if (sum & 1) {
            cout << "Can't\n";
            continue;
        }

        for (int j = 0; j <= sum; ++j)
            dp[j] = false, used[j] = 0;
        dp[0] = true;
        for (int i = 1; i <= 6; ++i) {
            for (int j = 1; j <= sum; ++j) {
                if (dp[j]) used[j] = 0;
                else if (j >= i && used[j - i] < a[i] && dp[j - i])
                    dp[j] = true, used[j] = used[j - i] + 1;
            }
        }
        cout << (dp[sum >> 1] ? "Can" : "Can't") << '\n';
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}