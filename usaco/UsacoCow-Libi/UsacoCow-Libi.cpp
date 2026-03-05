#include <iostream>
#include <algorithm>
#include <cmath>

#ifdef ONLINE_JUDGE
#define TEST
#else
#define TEST
#endif

typedef long long ll;

using namespace std;

constexpr int maxn = 100005, maxg = 100005;

constexpr ll sqr(const ll x) {
    return x * x;
}
constexpr ll myabs(const ll x) {
    return x < 0 ? -x : x;
}

struct Event {
    ll x, y;
    int t;
    void input() {
        cin >> x >> y >> t;
    }
    constexpr bool operator<(const Event &oth) const {
        return t < oth.t;
    }
    static constexpr ll sqrdist(const Event &a, const Event &b) {
        // return sqr(myabs(a.x - b.x) + myabs(a.y - b.y));
        return sqr(a.x - b.x) + sqr(a.y - b.y);
    }
    static bool coexist(Event a, Event b) {
        if (b < a) swap(a, b);
        return sqrdist(a, b) <= sqr(b.t - a.t);
    }
}grazings[maxn];

int g, n;

void input() {
    cin >> g >> n;
    for (int i = 1; i <= g; ++i)
        grazings[i].input();
}

void sortGrazings() {
    sort(grazings + 1, grazings + g + 1);
}

void clarifyCows() {
    int out = 0;
    Event alibi;
    while (n--) {
        alibi.input();
        const int bef_ind = lower_bound(grazings + 1, grazings + g + 1, alibi) - grazings - 1;
        const int aft_ind = lower_bound(grazings + 1, grazings + g + 1, alibi) - grazings;
        if ((bef_ind >= 1 && bef_ind <= g && !Event::coexist(alibi, grazings[bef_ind]))
            || (aft_ind >= 1 && aft_ind <= g && !Event::coexist(alibi, grazings[aft_ind]))
            ) ++out;
    }
    cout << out << '\n';
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif
    
    // type in your program here
    input(); sortGrazings(); clarifyCows();

    #ifndef TEST
    while (true);
    #endif

    return 0;
}