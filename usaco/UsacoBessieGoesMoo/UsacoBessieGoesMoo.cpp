#include <iostream>
#include <string>
#include <vector>

#ifdef ONLINE_JUDGE
#define TEST
#else
// #define TEST
#endif

#ifdef TEST
#define FIO
#endif

#ifndef TEST
#define DEBUG
#endif

typedef long long ll;
#define int ll

using namespace std;

#ifdef DEBUG
constexpr bool debug = true;
#else
constexpr bool debug = false;
#endif

class Letter {
public:
    ll poss[7];
    inline ll countAll() {
        ll rtn = 0;
        for (int i = 0; i < 7; ++i)
            rtn += poss[i];
        return rtn;
    }
};

Letter lets[128];

inline void input() {
    string c;
    int n, v;
    cin >> n;
    while (n--) {
        cin >> c >> v;
        ++(lets[(int)c[0]].poss)[(v % 7 + 7) % 7];
    }
}

inline ll count(vector<char> it, vector<int> app_it, const int rem = 0, const int mod = 7) {
    if (it.empty())
        return !rem;
    else {
        ll rtn = 0;
        const char bc = it.back();
        const int ba = app_it.back();
        it.erase(--it.end());
        app_it.erase(--app_it.end());
        for (int x = 0; x < 7; ++x) {
            if (lets[bc].poss[x])
                rtn += lets[bc].poss[x] * count(it, app_it, ((rem - x * ba) % mod + mod) % mod);
        }
        return rtn;
    }
    return 0;
}

signed main() {
    #ifdef FIO
    constexpr char *READ_FILE_NAME = "bgm.in";
    constexpr char *WRITE_FILE_NAME = "bgm.out";
    FILE *READ_FILE = freopen(READ_FILE_NAME, "r", stdin);
    FILE *WRITE_FILE = freopen(WRITE_FILE_NAME, "w", stdout);
    #endif

    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    input();
    ll pos1, pos2, pos3, pos12, pos23, pos13, pos123;
    ll all1, all2, all3;
    pos1 = count({ 'B', 'E', 'S', 'I' }, { 1, 2, 2, 1 });
    pos2 = count({ 'G', 'O', 'E', 'S' }, { 1, 1, 1, 1 });
    pos3 = count({ 'O', 'M' }, { 2, 1 });
    pos12 = 0;
    for (int g = 0; g < 7; ++g)
        for (int o = 0; o < 7; ++o)
            for (int e = 0; e < 7; ++e)
                for (int s = 0; s < 7; ++s)
                    if (!((g + o + e + s) % 7) && lets[int('G')].poss[g] && lets[int('O')].poss[o] && lets[int('E')].poss[e] && lets[int('S')].poss[s])
                        pos12 += count({ 'B','I' }, { 1,1 }, ((- e * 2 - s * 2) % 7 + 7) % 7);
    pos23 = 0;
    for (int g = 0; g < 7; ++g)
        for (int o = 0; o < 7; ++o)
            for (int e = 0; e < 7; ++e)
                for (int s = 0; s < 7; ++s)
                    if (!((g + o + e + s) % 7) && lets[int('G')].poss[g] && lets[int('O')].poss[o] && lets[int('E')].poss[e] && lets[int('S')].poss[s])
                        pos23 += count({ 'M' }, { 1 }, ((-o * 2) % 7 + 7) % 7);
    pos123 = 0;
    for (int g = 0; g < 7; ++g)
        for (int o = 0; o < 7; ++o)
            for (int e = 0; e < 7; ++e)
                for (int s = 0; s < 7; ++s)
                    for (int m = 0; m < 7; ++m)
                        if (!((g + o + e + s) % 7) && !((m + o + o) % 7) && lets[int('G')].poss[g] && lets[int('O')].poss[o] && lets[int('E')].poss[e] && lets[int('S')].poss[s] && lets[int('M')].poss[m])
                            pos123 += count({ 'B','I' }, { 1,1 }, ((- e * 2 - s * 2) % 7 + 7) % 7);

    ll ans = 0;
    ans += (pos1 * lets[(int)'G'].countAll() * lets[(int)'O'].countAll() * lets[(int)'M'].countAll());
    ans += (pos2 * lets[(int)'B'].countAll() * lets[(int)'I'].countAll() * lets[(int)'M'].countAll());
    ans += (pos3 * lets[(int)'B'].countAll() * lets[(int)'E'].countAll()) * lets[(int)'S'].countAll() * lets[(int)'I'].countAll() * lets[(int)'G'].countAll();
    ans -= (pos12 * lets[(int)'M'].countAll());
    ans -= (pos23 * lets[(int)'B'].countAll() * lets[(int)'I'].countAll());
    ans -= (pos1 * pos3 * lets[(int)'G'].countAll());
    ans += (pos123);
    cout << ans;

    #ifndef TEST
    while (true);
    #endif

    return 0;
}
// 6b5e3s3i3o3m2g
// 25 
// B 0
// B 0
// B 0
// B 0
// B 0
// B 0
// E 0
// E 0
// E 0
// E 0
// E 0
// S 0
// S 0
// S 0
// I 0
// I 0
// I 0
// O 0
// O 0
// O 0
// M 0
// M 0
// M 0
// G 0
// G 0