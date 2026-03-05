#include <iostream>
#include <algorithm>
#include <cstring>

#ifdef ONLINE_JUDGE
#define TEST
#else
// #define TEST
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

constexpr int maxn = 100010, ext = 10;

int N, C;
bool targets[(maxn << 1) + ext], cur_targets[(maxn << 1) + ext];
char opers[maxn + ext];
int offset_res[5], offset_shot[5][(maxn << 1) + ext];

void input() {
    int tmp;
    cin >> N >> C;
    for (int i = 1; i <= N; ++i)
        cin >> tmp, targets[tmp + maxn] = true;
    for (int i = 1; i <= C; ++i)
        cin >> opers[i];
}

constexpr int offsets[5] = { 0,-1,-2,1,2 };
void simulate(const int offset, int *res, int shot[]) {
    memcpy(cur_targets, targets, sizeof(cur_targets));
    
    *res = 0;
    int pos = offsets[offset];
    for (int i = 1; i <= C; ++i) {
        if (opers[i] == 'F') {
            if (cur_targets[pos + maxn])
                ++*res, cur_targets[pos + maxn] = false;
            ++shot[pos + maxn];
        } else pos += (opers[i] == 'R' ? 1 : -1);
    }
}

void output() {
    int ans = offset_res[0], pos = 0;
    for (int i = 1; i <= C; ++i) {
        if(opers[i] == 'F')
            for (int offset = 1; offset < 5; ++offset)
                if (targets[pos + offsets[offset] + maxn])
                    if (!--offset_shot[offset][pos + offsets[offset] + maxn])
                        --offset_res[offset];
        
        if (opers[i] != 'F') {
            int anti_dir = (opers[i] == 'R' ? 1 : 3);
            ans = max(offset_res[anti_dir] + (targets[pos + maxn] && !offset_shot[anti_dir][pos + maxn]), ans);
            ans = max(offset_res[anti_dir + 1], ans);
        } else {
            ans = max(offset_res[1], ans);
            ans = max(offset_res[3], ans);
        }
        
        if (opers[i] == 'F') {
            for (int offset = 1; offset < 5; ++offset)
                if (targets[pos + maxn])
                    if (!offset_shot[offset][pos + maxn]++)
                        ++offset_res[offset];
        } else pos += (opers[i] == 'R' ? 1 : -1);
    }
    cout << ans << '\n';
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif
    
    // type in your program here
    input();
    for (int offset = 0; offset < 5; ++offset)
        simulate(offset, &offset_res[offset], offset_shot[offset]);
    output();

    #ifndef TEST
    while (true);
    #endif

    return 0;
}