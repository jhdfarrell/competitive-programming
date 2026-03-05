#include <iostream>
#include <bits/stdc++.h>
#include <cstdio>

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

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    int T; cin >> T;
    while (T--) {
        int n; cin >> n;
        vector<int> a(n);
        for (int i = 0; i < n; ++i)
            cin >> a[i];
        sort(a.begin(), a.end());
        int ans = n;
        queue<int> que;
        for (int i = 0; i < n; ++i) {
            que.push(i);
            while (que.size() > 2 && a[que.front()] + a[que.front() + 1] <= a[i])
                que.pop();
            ans = min(n - (int)que.size(), ans);
        }
        cout << ans << '\n';
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}