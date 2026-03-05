#include <iostream>
#include <algorithm>
#include <queue>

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

constexpr int maxk = 755;

struct QueNode {
    int i, j, val;
    constexpr bool operator<(const QueNode &oth) const {
        return val > oth.val;
    }
};

int k, a[maxk][maxk];
int kleast[maxk], cpy[maxk];

inline void addup(const int compete[]) {
    priority_queue<QueNode> que;
    for (int i = 1; i <= k; ++i)
        que.push({ i,1,(cpy[i] = kleast[i]) + compete[1] });
    for (int i = 1; i <= k; ++i) {
        const QueNode tp = que.top(); que.pop();
        kleast[i] = tp.val;
        que.push({ tp.i,tp.j + 1,cpy[tp.i] + compete[tp.j + 1] });
    }
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    while (cin >> k) {
        for (int i = 1; i <= k; ++i) {
            for (int j = 1; j <= k; ++j)
                cin >> a[i][j];
            a[i][k + 1] = 0x3fffffff;
            sort(a[i] + 1, a[i] + k + 1);
        }
        
        for (int i = 1; i <= k; ++i)
            kleast[i] = a[1][i];
        for (int i = 2; i <= k; ++i)
            addup(a[i]);

        for (int i = 1; i < k; ++i)
            cout << kleast[i] << ' ';
        cout << kleast[k] << '\n';
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}