#include <iostream>
#include <algorithm>
#include <cstring>
#include <map>

// #define SUBMIT

using namespace std;

// constexpr int maxn = 200007;
constexpr int maxn = 1007;

struct Event {
    int t, num;
}events[maxn][maxn];
int n_events[maxn];

inline constexpr bool cmpEvent(Event a, Event b) {
    return a.t < b.t;
}

int h[maxn], a[maxn], t[maxn];

int orig[maxn];
map<int, int> app;

int main() {
    int T, n;
    
    cin >> T;
    while (T--) {
        memset(n_events, 0, sizeof(n_events));
        memset(orig, 0, sizeof(orig));
        app.clear();

        cin >> n;
        for (int i = 1; i <= n; ++i)
            cin >> h[i];
        for (int i = 1; i <= n; ++i)
            cin >> a[i];
        for (int i = 1; i <= n; ++i)
            cin >> t[i];
        for (int i = 1; i <= n; ++i) {
            for (int j = 1; j <= n; ++j) {
                if (i == j)
                    continue;
                if (h[j] > h[i]) {
                    ++orig[i];
                    if (a[j] < a[i]) {
                        events[i][++n_events[i]].num = -1;
                        events[i][n_events[i]].t = (h[j] - h[i] + a[i] - a[j] - 1) / (a[i] - a[j]);
                        cout << i << ' ' << j << ' ' << events[i][n_events[i]].t << endl;
                    }
                } else {
                    if (a[j] > a[i]) {
                        events[i][++n_events[i]].num = 1;
                        events[i][n_events[i]].t = (h[i] - h[j] + a[j] - a[i]) / (a[j] - a[i]);
                        cout << i << ' ' << j << ' ' << "t "<< events[i][n_events[i]].t << endl;
                    }
                }
            }
            sort(events[i] + 1, events[i] + n_events[i] + 1, cmpEvent);
            int num = orig[i], stat;
            if (num == t[i])
                ++app[0], stat = 1;
            else stat = 0;
            for (int j = 1; j <= n_events[i]; ++j) {
                num += events[i][j].num;
                if (num == t[i]) {
                    if (!stat)
                        ++app[events[i][j].t];
                } else if (stat)
                    --app[events[i][j].t];
            }
        }
        int ans = 0x7fffffff;
        int sat = 0;
        for (auto i = app.begin(); i != app.end(); ++i) {
            cout << "preans: " << (*i).first << ' ' << (*i).second << endl;
            sat += (*i).second;
            if (sat == n) {
                ans = (*i).first;
                break;
            }
        }
        if (ans != 0x7fffffff)
            cout << ans << '\n';
        else cout << "-1\n";
    }

#ifndef SUBMIT
    while (1);
#endif
    return 0;
}