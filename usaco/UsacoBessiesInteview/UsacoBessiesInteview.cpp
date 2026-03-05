#include <bits/stdc++.h>

#ifdef ONLINE_JUDGE
#define TEST
#else
#define TEST
#endif

#ifdef TEST
// #define FIO
#endif

#ifndef TEST
#define DEBUG
#endif

#define f first
#define s second

typedef long long ll;

using namespace std;

#ifdef DEBUG
constexpr bool debug = true;
#else
constexpr bool debug = false;
#endif

constexpr int maxn = 300010;

bool marked[maxn];
int t[maxn];

int main() {
    #ifdef FIO
    constexpr char *READ_FILE_NAME = "";
    constexpr char *WRITE_FILE_NAME = "";
    FILE *READ_FILE = freopen(READ_FILE_NAME, "r", stdin);
    FILE *WRITE_FILE = freopen(WRITE_FILE_NAME, "w", stdout);
    #endif

    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    int n, m;
    
    cin >> n >> m;
    typedef pair<ll, int> pli;
    priority_queue<pli, vector<pli>, greater<pair<ll, int>>> que;
    for (int i = 1; i <= n; ++i) {
        cin >> t[i];
        if (i <= m)
            que.push({ t[i], i });
    }
    
    vector<vector<int>> grs;
    int cur = m;
    ll ans1;
    while (cur <= n) {
        const pli p = que.top();
        grs.push_back({});
        auto bck = --grs.end();
        do {
            que.push({ que.top().f + t[++cur], que.top().s });
            if (cur > n)
                ans1 = que.top().f, marked[que.top().s] = true;
            bck->push_back(que.top().s);
            que.pop();
        } while (!que.empty() && que.top().f == p.f && cur <= n);
        while (!que.empty() && que.top().f == p.f) {
            bck->push_back(que.top().s);
            que.pop();
        }
        if (bck->size() == 1)
            grs.erase(--grs.end());
    }

    

    for (auto it = --grs.end(); it >= grs.begin(); --it) {
        bool intersected = false;
        for (auto itt = it->begin(); itt != it->end(); ++itt)
            if (marked[*itt]) {
                intersected = true;
                break;
            }
        if (intersected)
            for (auto itt = it->begin(); itt != it->end(); ++itt)
                marked[*itt] = true;
    }

    cout << ans1 << '\n';
    for (int i = 1; i <= m; ++i)
        cout << marked[i];

    #ifndef TEST
    while (true);
    #endif

    return 0;
}