#include <iostream>
#include <vector>
#define TEST
// #define DEBUG

using namespace std;

constexpr int maxn = 100007;

int h[maxn];
vector<int> hay[maxn];
vector<int> ans;

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    int T, n;

    cin >> T;
    while (T--) {
        for (int i = 1; i <= n; ++i)
            hay[i].clear();
        ans.clear();

        cin >> n;
        for (int i = 1; i <= n; ++i) {
            cin >> h[i];
            hay[h[i]].push_back(i);
        }
        
        for (int i = 1; i <= n; ++i) {
            bool valid = false;
            for (int st = 0, ed = 1; ed < hay[i].size(); ++ed) {
                if (st == ed)
                    continue;
                if ((ed - st + 1) * 2 > hay[i][ed] - hay[i][st] + 1) {
                    valid = true;
                    break;
                } else st = ed;
            }
            
            if (valid)
                ans.push_back(i);
        }

        if (!ans.empty()) {
            for (int i = 0; i < ans.size() - 1; ++i)
                cout << ans[i] << ' ';
            cout << ans[ans.size() - 1] << '\n';
        } else cout << "-1\n";
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}