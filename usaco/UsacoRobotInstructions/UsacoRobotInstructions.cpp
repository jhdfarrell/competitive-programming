#include <iostream>
#include <vector>
#include <map>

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

typedef long long ll;

using namespace std;

#ifdef DEBUG
constexpr bool debug = true;
#else
constexpr bool debug = false;
#endif

constexpr int maxn = 40;

int n, step_x[maxn >> 1 | 1], step_y[maxn >> 1 | 1];
ll ans[maxn + 1];

constexpr int lowbit(const int x) {
    return x & -x;
}
inline int popcount(int x) {
    int rtn = 0;
    for (; x; x -= lowbit(x))
        ++rtn;
    return rtn;
}

inline pair<ll, ll> find(const int sx, const int sy, int sit, const int dir) {
    pair<ll, ll> rtn = { sx,sy };
    for (int i = 0; i < n + 1 >> 1; ++i) {
        rtn.first += step_x[i] * (sit & 1) * dir;
        rtn.second += step_y[i] * (sit & 1) * dir;
        sit >>= 1;
    }
    return rtn;
}

int main() {
    #ifdef FIO
    constexpr char *READ_FILE_NAME = ".in";
    constexpr char *WRITE_FILE_NAME = ".out";
    FILE *READ_FILE = freopen(READ_FILE_NAME, "r", stdin);
    FILE *WRITE_FILE = freopen(WRITE_FILE_NAME, "w", stdout);
    #endif
    
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    int xg, yg;
    map<pair<ll, ll>, vector<pair<int, int>>> mp;
    
    cin >> n >> xg >> yg;
    
    const int fposs = 1 << (n >> 1);
    
    for (int i = 0; i < n >> 1; ++i)
        cin >> step_x[i] >> step_y[i];
    step_x[n >> 1] = step_y[n >> 1] = 0;
    
    for (int sit = 0; sit < fposs; ++sit) {
        const pair<ll, ll> pos = find(0, 0, sit, 1);
        const int pop_count = popcount(sit);
        
        bool flag = false;
        for (auto it = mp[pos].begin(); it != mp[pos].end(); ++it) {
            if (it->first == pop_count) {
                ++it->second;
                flag = true;
                break;
            }
        }
        if (!flag) mp[pos].push_back({ pop_count,1 });
    }

    const int sposs = 1 << (n + 1 >> 1);
    
    for (int i = 0; i < n + 1 >> 1; ++i)
        cin >> step_x[i] >> step_y[i];
    
    for (int sit = 0; sit < sposs; ++sit) {
        const pair<ll, ll> pos = find(xg, yg, sit, -1);
        const int pop_count = popcount(sit);
        
        for (auto it = mp[pos].begin(); it != mp[pos].end(); ++it)
            ans[pop_count + it->first] += it->second;
    }

    for (int i = 1; i <= n; ++i)
        cout << ans[i] << '\n';

    #ifndef TEST
    while (true);
    #endif

    return 0;
}