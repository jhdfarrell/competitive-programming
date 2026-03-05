#include <iostream>
#include <cstdio>
#include <string>
#include <algorithm>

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

constexpr int maxn = 200010;

class TreeArray {
private:
    int arr[maxn];
    static constexpr int lowbit(const int x) {
        return x & -x;
    }
public:
    void add(int x, const int d) {
        for (; x < maxn; x += lowbit(x))
            arr[x] += d;
    }
    int query(int x) {
        int rtn = 0;
        for (; x; x -= lowbit(x))
            rtn += arr[x];
        return rtn;
    }
} tree;

int n, m, diff[maxn];
string a, b, ans;
pair<int, int> queries[maxn];

void update(const string a) {
    for (int i = 1; i <= n; ++i) {
        if (char(a[i]) > char(ans[i])) {
            ans = a;
            return;
        } else if (char(a[i]) < char(ans[i]))
            return;
    }
}

void dfs(const int ind, string cur) {
    // cout << ind << ' ' << cur << '\n';
    if (ind == m + 1) {
        update(cur);
        return;
    }
    dfs(ind + 1, cur);
    for (int i = queries[ind].first; i <= queries[ind].second; ++i) {
        ++diff[i];
        if (diff[i] & 1)
            cur[i] = b[i];
        else cur[i] = a[i];
    }
    dfs(ind + 1, cur);
    for (int i = queries[ind].first; i <= queries[ind].second; ++i)
        --diff[i];
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    cin >> n >> m >> a >> b;
    if (n <= 20 && m <= 20) {
        a = "0" + a, b = "0" + b;
        for (int i = 1; i <= m; ++i)
            cin >> queries[i].first >> queries[i].second;
        ans = a;
        dfs(1, a);
        cout << ans.substr(1);
    } else {
        a = "0" + a;
        b = "0" + b;
        for (int i = 1; i <= m; ++i) {
            cin >> queries[i].first >> queries[i].second;
        }
        sort(queries + 1, queries + m + 1);
        for (int i = 1, x, y; i <= m; ++i) {
            x = queries[i].first, y = queries[i].second;
            if ((tree.query(x) & 1) ^ (char(b[x]) > char(a[x]))) {
                tree.add(x, 1), tree.add(y + 1, -1);
            }
        }
        for (int i = 1; i <= n; ++i) {
            if (tree.query(i) & 1)
                cout << b[i];
            else cout << a[i];
        }
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}