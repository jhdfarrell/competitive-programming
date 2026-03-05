#include <iostream>
#include <algorithm>

#ifdef ONLINE_JUDGE
#define TEST
#else
#define TEST
#endif

typedef long long ll;

using namespace std;

constexpr int maxn = 310;

int n, r[maxn][maxn], ans[maxn];

void input() {
    cin >> n;
    for (int i = 1; i <= n; ++i)
        for (int j = i; j <= n; ++j)
            cin >> r[i][j];
}

bool check(const int blank, const int nw) {
    int mn = nw, mx = nw;
    for (int i = blank - 1; i; --i) {
        mn = min(mn, ans[i]), mx = max(mx, ans[i]);
        if (r[i][blank] != mx - mn)
            return false;
    }
    return true;
}
void solve() {
    ans[1] = 0, ans[2] = r[1][2];
    for (int i = 3; i <= n; ++i) {
        const int ansi[2] = { ans[i - 1] + r[i - 1][i],ans[i - 1] - r[i - 1][i] };
        if (check(i, ansi[0]))
            ans[i] = ansi[0];
        else ans[i] = ansi[1];
    }
}

void push() {
    // int offset = 0;
    // for (int i = 1; i <= n; ++i) {
    //     if(ans[i]<)
    // }
}

void output() {
    for (int i = 1; i < n; ++i)
        cout << ans[i] << ' ';
    cout << ans[n];
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    input();
    solve();
    push();
    output();

    #ifndef TEST
    while (true);
    #endif

    return 0;
}