#include <iostream>
#define TEST
// #define DEBUG

using namespace std;

constexpr int maxn = 100007;

bool broken[maxn], q[maxn];
int v[maxn];

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif
    
    int n, s;
    
    cin >> n >> s;
    for (int i = 1; i <= n; ++i)
        cin >> q[i] >> v[i];

    bool dir = 1;
    int sp = 1, ans = 0, lst = 0;
    while (true) {
        if (s < 1 || s > n)
            break;
        if (q[s]) {
            if (sp >= v[s] && !broken[s])
                broken[s] = true, ++ans;
            s += dir ? sp : -sp;
        } else {
            if (v[s] || !lst)
                lst = s, sp += v[s], dir = !dir, s += dir ? sp : -sp;
            else if (v[lst])
                s = lst, lst = s, dir = !dir;
            else break;
        }
    }
    
    cout << ans;

    #ifndef TEST
    while (true);
    #endif

    return 0;
}