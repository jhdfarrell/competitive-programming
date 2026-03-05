#include <iostream>
#include <algorithm>
#include <string>
#include <cstring>
#include <vector>

using namespace std;

const int maxn = 2007;

int n, ans[maxn];

int to[maxn];
string str[maxn];
vector<int> next[maxn];

bool vis[maxn];

void dfs(int x, int dp) {
    if (vis[x])
        return;
    vis[x] = 1;
    ans[x] = max(ans[x], dp);
    // cout << x << ' ' << str[x] << ' ' << ans[x] << endl;

    for (auto i = ::next[x].begin(); i != ::next[x].end(); i++) {
        dfs(*i, dp + 1);
    }

    // cout << "out" << endl;
}

int main() {
    ios::sync_with_stdio(0);

    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> str[i];
        for (int j = 1; j < i; j++) {
            if (str[i].find(str[j]) == 0) {
                ::next[j].push_back(i);
                to[i]++;
            }
        }
    }
    
    for (int i = 1; i <= n; i++) {
        if (!to[i]) {
            memset(vis, 0, sizeof(vis));
            dfs(i, 1);
        }
    }

    int mx_ans = 0;
    for (int i = 1; i <= n; i++)
        mx_ans = max(mx_ans, ans[i]);

    printf("%d", mx_ans);

#ifndef ONLINE_JUDGE
    system("pause");
#endif

    return 0;
}