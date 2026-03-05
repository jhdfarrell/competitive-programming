#include <iostream>

#ifdef ONLINE_JUDGE
#define TEST
#else
#define TEST
#endif

typedef long long ll;

using namespace std;

constexpr int maxn = 100005;

int n, sum, lft[maxn];

inline void input() {
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> lft[i], sum += lft[i];
}

inline void simulate() {
    int pos = 1;
    bool prep = true, dir = false;
    while (sum--) {
        if (pos == 1 || pos == n + 1 || lft[pos - !dir] == 1 && !prep || !lft[pos - !dir])
            dir = !dir, prep = true;
        cout << (dir ? 'R' : 'L');
        if (dir) {
            if (--lft[pos++])
                prep = false;
        } else if (--lft[--pos])
            prep = false;
    }
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif
    
    // type in your program here
    input(); simulate();

    #ifndef TEST
    while (true);
    #endif

    return 0;
}