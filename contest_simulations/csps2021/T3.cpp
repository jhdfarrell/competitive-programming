#include <iostream>
#include <queue>
#include <string>
using namespace std;

typedef long long ll;

constexpr bool local = false;
constexpr bool fio = false;

constexpr int maxn = 100;
const string inf = "RRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRR";

int n;
deque<int> orig;

string cur;
int sim[maxn << 1];
void dfs(int ind, const deque<int> &orig, string &ans) {
    if (ind == n << 1) {
        deque<int> cpy = orig;
        for (int i = 0; i < n << 1; ++i)
            if (cur[i] == 'L')
                sim[i] = cpy.front(), cpy.pop_front();
            else sim[i] = cpy.back(), cpy.pop_back();
        for (int i = 0; i < n; ++i)
            if (sim[i] != sim[(n << 1) - i - 1])
                return;
        ans = min(cur, ans);
        return;
    }
    cur[ind] = 'L';
    dfs(ind + 1, orig, ans);
    cur[ind] = 'R';
    dfs(ind + 1, orig, ans);
}

int main() {
    if (local && fio) {
        ios::sync_with_stdio(0);
        cin.tie(0), cout.tie(0);
        freopen(".in", "r", stdin);
        freopen(".out", "w", stdout);
    }

    int T; cin >> T;
    while (T--) {
        orig.clear();
        
        cin >> n;
        for (int i = 0, a; i < (n << 1); ++i)
            cin >> a, orig.push_back(a);
        
        string ans = inf;
        cur.resize(n << 1);
        dfs(0, orig, ans);
        
        if (ans == inf) cout << "-1\n";
        else cout << ans << "\n";
    }

    if (local && !fio)while (true);
    return 0;
}