#include <iostream>
#include <string>
#include <cstring>

#ifdef ONLINE_JUDGE
#define TEST
#else
#define TEST
#endif

typedef long long ll;

using namespace std;

bool circled[128];
char vis[128];
int ans, bec[128], bel[128];
string in, out;

void init() {
    ans = 0;
    memset(vis, 0, sizeof(vis));
    memset(bec, 0, sizeof(bec));
    memset(circled, 0, sizeof(circled));
}

void input() {
    cin >> in >> out;
}

bool limitJudge() {
    if (in == out)
        return false;
    for (int i = 0; i < in.size(); ++i)
        vis[out[i]] = true;
    int cnt = 0;
    for (char c = 'A'; c <= 'Z'; ++c)
        cnt += vis[c] + vis[c + 'a' - 'A'];
    memset(vis, 0, sizeof(vis));
    return cnt == 52;
}

bool analyze() {
    for (int i = 0; i < in.size(); ++i)
        if (bec[in[i]] && bec[in[i]] != out[i])
            return false;
        else bec[in[i]] = out[i];
    return true;
}

void dfs(const char c, const char st) {
    bel[c] = st;
    if (bec[c] == c || !bec[c])
        return;
    vis[c] = st, ++ans;
    if (bec[c] == st)
        ++ans, circled[st] = true;
    else if (!vis[bec[c]])
        dfs(bec[c], st);
    else if (circled[bel[bec[c]]])
        --ans, circled[bel[bec[c]]] = false;
}
void solve() {
    for (char c = 'A'; c <= 'Z'; ++c) {
        if (!vis[c])
            dfs(c, c);
        if (!vis[c + 'a' - 'A'])
            dfs(c + 'a' - 'A', c + 'a' - 'A');
    }
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif
    
    // type in your program here
    int T;
    cin >> T;
    while (T--) {
        init();
        input();
        if (limitJudge()) {
            cout << "-1\n";
            continue;
        }
        if (analyze()) {
            solve();
            cout << ans << '\n';
        } else cout << "-1\n";
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}