#include <iostream>
#include <vector>
#include <cstring>
#include <queue>
#include <algorithm>

#ifdef ONLINE_JUDGE
#define TEST
#else
#define TEST
#endif

typedef long long ll;

using namespace std;

constexpr int maxn = 200005;

struct Flight {
    int takeoff_time, arrive_airport, arrive_time;
    void input() {
        cin >> takeoff_time >> arrive_airport >> arrive_time;
    }
    constexpr bool operator>(const Flight &oth) const {
        return takeoff_time > oth.takeoff_time;
    }
};

struct Bessie {
    int airport, time, time_aft_layover;
};

int n, layover[maxn], dis[maxn], st[maxn];
vector<Flight> flights[maxn];

void input() {
    int m, c, r, d, s;
    cin >> n >> m;
    while (m--) {
        cin >> c >> r >> d >> s;
        flights[c].push_back((Flight){ r,d,s });
    }
    for (int i = 1; i <= n; ++i) {
        sort(flights[i].begin(), flights[i].end(), greater<Flight>());
        cin >> layover[i];
    }
}

void bfs() {
    memset(dis, 0x3f, sizeof(dis));
    queue<Bessie> bessies; bessies.push({ 1,0,0 }); dis[1] = 0;
    while (!bessies.empty()) {
        const Bessie bessie = bessies.front(); bessies.pop();
        const int airport = bessie.airport, time = bessie.time, time_aft_layover = bessie.time_aft_layover;
        if (time > dis[airport]) continue;
        for (; st[airport] < flights[airport].size() && flights[airport][st[airport]].takeoff_time >= time_aft_layover; ++st[airport]) {
            const Flight flight = flights[airport][st[airport]];
            const int arrive_airport = flight.arrive_airport;
            const int arrive_time = flight.arrive_time;
            if (arrive_time < dis[arrive_airport]) {
                bessies.push({ arrive_airport, arrive_time, arrive_time + layover[arrive_airport] });
                dis[arrive_airport] = arrive_time;
            }
        }
    }
}

void output() {
    for (int i = 1; i <= n; ++i) {
        if (dis[i] == 0x3f3f3f3f)
            cout << "-1\n";
        else cout << dis[i] << '\n';
    }
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif
    
    // type in your program here
    input(); bfs(); output();

    #ifndef TEST
    while (true);
    #endif
    
    return 0;
}