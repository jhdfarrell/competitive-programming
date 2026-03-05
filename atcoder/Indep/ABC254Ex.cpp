#include <iostream>
#include <vector>
#include <queue>
#define ONLINE_JUDGE
#ifndef ONLINE_JUDGE
#define DEBUG
#endif

using namespace std;

priority_queue<int, vector<int>, less<int>> que_a;
priority_queue<int, vector<int>, less<int>> que_b;

inline int read() {
    char c;
    int rtn = 0;
    for (c = getchar(); c < '0' || c > '9'; c = getchar());
    for (; c >= '0' && c <= '9'; c = getchar())
        rtn = rtn * 10 + c - 48;
    return rtn;
}

int main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
#endif

    int n;
    n = read();
    for (int i = 1; i <= n; ++i) {
        que_a.push(read());
    }
    for (int i = 1; i <= n; ++i) {
        que_b.push(read());
    }
    int ans = 0;
    for (int atop, btop; n; ) {
        atop = que_a.top();
        btop = que_b.top();
#ifdef DEBUG
        cout << atop << ' ' << btop << '\n';
#endif
        if (atop == btop) {
            n--;
            que_a.pop();
            que_b.pop();
        } else if (atop > btop) {
            ++ans;
            que_a.pop();
            que_a.push(atop >> 1);
        } else {
            if (btop & 1) {
                cout << "-1";
#ifndef ONLINE_JUDGE
                while (1);
#endif
                return 0;
            }
            ++ans;
            que_b.pop();
            que_b.push(btop >> 1);
        }
    }
    cout << ans;

#ifndef ONLINE_JUDGE
    while (1);
#endif
    
    return 0;
}