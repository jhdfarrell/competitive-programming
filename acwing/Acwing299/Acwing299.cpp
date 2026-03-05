#include <iostream>
#include <cstdio>
#include <algorithm>
#include <stack>
#include <queue>
#include <vector>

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

constexpr int maxn = 100010, mlg = 18;
constexpr ll inf = 0x3f3f3f3f3f3f3f3f;

bool popped[maxn];
int n, a[maxn], st[mlg][maxn], lg2[1 << mlg];
ll m, f[maxn], pre[maxn], latest[maxn];

void init_st() {
    for (int i = 1; i <= n; ++i)
        st[0][i] = a[i];
    for (int k = 1; k < mlg; ++k)
        for (int i = 1; i + (1 << k) - 1 <= n; ++i)
            st[k][i] = max(st[k - 1][i], st[k - 1][i + (1 << k - 1)]);
}

int get_max(int l, int r) {
    int k = lg2[r - l + 1];
    return max(st[k][l], st[k][r - (1 << k) + 1]);
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    for (int k = 0; k < mlg; ++k)
        for (int i = 1 << k; i < 1 << k + 1; ++i)
            lg2[i] = k;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i], pre[i] = pre[i - 1] + a[i];
        if (a[i] > m) {
            cout << "-1";
            return 0;
        }
    }
    init_st();
    deque<int> que;
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> prio_que;
    for (int i = 1, j = 0; i <= n; ++i) {
        while (!que.empty() && pre[i] - pre[que.front()] > m)
            popped[que.front()] = true, que.pop_front();
        while (!que.empty() && a[i] > a[que.back()])
            popped[que.back()] = true, que.pop_back();
        f[i] = inf;
        if (!que.empty()) {
            latest[que.back()] = max(f[que.back()] + a[i], latest[que.back()]);
            pair<ll, int> top = prio_que.top();
            while (popped[top.second] || top.first != latest[top.second]) {
                prio_que.pop();
                if (!popped[top.second])
                    prio_que.push(make_pair(latest[top.second], top.second));
                top = prio_que.top();
            }
            f[i] = top.first;
        }
        // if(!prio_que.empty())cout << "top: " << prio_que.top().first << '\n';
        que.push_back(i);
        while (pre[i] - pre[j] > m) ++j;
        // cout << f[i] << ' ';
        f[i] = min(f[i], f[j] + get_max(j + 1, i));
        // cout << f[j] + get_max(j + 1, i) << '\n';
        latest[i] = f[i];
        prio_que.push(make_pair(latest[i], i));
    }
    cout << f[n];

    #ifndef TEST
    while (true);
    #endif

    return 0;
}