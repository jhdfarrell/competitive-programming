#include <iostream>
#include <string>
#include <unordered_map>
#define reg register

using namespace std;

constexpr int maxn = 10010;

unordered_map<string, int> mp;
string str[maxn];

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    reg int T, n;
    cin >> T;
    for (; T--; ) {
        mp.clear();
        cin >> n;
        bool flag = 0;
        for (reg int j = 1; j <= n; ++j) {
            cin >> str[j];
            for (reg int i = 1; !flag && i <= str[j].length(); ++i)
                ++mp[str[j].substr(0, i)];
        }
        for (reg int j = 1; j <= n; ++j) {
            if (mp[str[j]] > 1) {
                flag = 1;
                break;
            }
            }
        if (flag) {
            puts("NO");
        } else {
            puts("YES");
        }
    }

#ifndef ONLINE_JUDGE
    while (1);
#endif
    return 0;
}