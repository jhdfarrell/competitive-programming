#include <iostream>
#include <string>
#include <queue>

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

constexpr int maxn = 300000, ext = 10;

ll dp[maxn + ext];

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here    
    int n;
    string str;

    cin >> str;
    n = str.length();
    str = "0" + str;

    ll ans = 0;
    queue<int> wait_list[5];
    int last[6] = { -1, -1, -1, -1, -1, -1 };

    for (int i = 1; i <= n; ++i) {
        switch (str[i]) {
        case 'b':
            wait_list[0].push(i);
            break;
        case 'e':
            wait_list[1].push(i);
            last[5] = i;
            break;
        case 's':
            wait_list[2].push(i);
            wait_list[3].push(i);
            break;
        case 'i':
            wait_list[4].push(i);
            break;
        }
        if (~last[5])
            for (int i = 4; ~i; --i) {
                while (!wait_list[i].empty() && wait_list[i].front() < last[i + 1])
                last[i] = wait_list[i].front(), wait_list[i].pop();
            }
        if ((~last[0]) && last[0] < last[1] && last[1] < last[2] && last[2] < last[3] && last[3] < last[4] && last[4] < last[5]) {
            dp[i] = dp[last[0] - 1] + last[0];
            ans += dp[i];
        }
    }

    cout << ans << '\n';

    #ifndef TEST
    while (true);
    #endif

    return 0;
}