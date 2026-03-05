#include <bits/stdc++.h>
using namespace std;

int range(int a, int b) {
    return rand() % (b - a + 1) + a;
}

#define ONLINE_JUDGE
int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    #endif

    int T = 10;
    cout << T << '\n';
    srand(time(0));
    while (T--) {
        // int n = range(1, 30);
        // // cout << n << '\n';
        // for (int i = 1; i <= n; ++i)
        //     cout << char(range(0, 4) + 'a');
        // cout << '\n';
        cout << range(1, 3000) << ' ' << range(1, 10000) << '\n';
    }

    #ifndef ONLINE_JUDGE
    while (true);
    #endif
    return 0;
}