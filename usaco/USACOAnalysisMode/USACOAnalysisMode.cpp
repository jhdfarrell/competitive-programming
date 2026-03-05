#include <iostream>
#include <algorithm>

#define TEST

using namespace std;

constexpr int maxn = 100007;

char ans[maxn];

int main() {
#ifdef TEST
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
#endif
    
    int T, n, k;

    cin >> T;
    while (T--) {
        cin >> n >> k;

        char c;
        bool lst_occu = false;
        int lstg = -k, lsth = -k;
        for (int i = 1; i <= n; ++i)
            ans[i] = '.';
        for (int i = 1; i <= n; ++i) {
            do cin >> c;
            while (c != 'G' && c != 'H');
            if (c == 'G') {
                if (lstg + k < i) {
                    if (!lst_occu) {
                        if (i + k < n)
                            ans[i + k] = 'G';
                        else {
                            ans[n] = 'G';
                            lst_occu = true;
                        }
                    } else ans[n - 1] = 'G';
                    lstg = i + k;
                }
            } else {
                if (lsth + k < i) {
                    if (!lst_occu) {
                        if (i + k < n)
                            ans[i + k] = 'H';
                        else {
                            ans[n] = 'H';
                            lst_occu = true;
                        }
                    } else ans[n - 1] = 'H';
                    lsth = i + k;
                }
            }
        }
        
        int cnt = 0;
        for (int i = 1; i <= n; ++i)
            if (ans[i] != '.')
                ++cnt;
        
        cout << cnt << '\n';
        for (int i = 1; i <= n; ++i)
            cout << ans[i];
        cout << '\n';
    }

#ifndef TEST
    while (1);
#endif
    return 0;
}