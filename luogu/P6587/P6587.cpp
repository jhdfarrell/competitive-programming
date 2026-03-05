#include <iostream>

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

constexpr int MAXX = 20, EXT = 10;

int N, M;
ll trie[(1 << MAXX + 1) + EXT][2];

void input() {
    int inp;
    cin >> N >> M;
    for (int i = 1; i <= N; ++i) {
        cin >> inp;
        for (int k = 0, pt = 1, tmp = i; k <= MAXX; ++k) {
            trie[pt][0] += inp;
            if (tmp & 1) pt = pt << 1;
            else pt = pt << 1 | 1;
            tmp >>= 1;
        }
    }
}

void queries() {
    int opt, x, y, v;
    ll lst = 0;
    while (M--) {
        cin >> opt;
        if (lst + opt & 1) {
            cin >> x >> y;
            if (y > N) {
                cout << 0 << '\n';
                lst = 0;
                continue;
            }

            int pt = 1;
            ll sum_trie_1 = 0;
            const int n_app = (y ? (N - y >> x) + 1 : (N >> x));
            for (int k = 0; k < x; ++k) {
                sum_trie_1 += trie[pt][1];
                if (y & 1) pt = pt << 1;
                else pt = pt << 1 | 1;
                y >>= 1;
            }

            lst = trie[pt][0] + sum_trie_1 * n_app;
            cout << lst << '\n';
        } else {
            cin >> x >> y >> v;
            if (y > N) continue;

            int pt = 1;
            const ll delta = (y ? (ll)v * ((N - y >> x) + 1) : (ll)v * (N >> x));
            for (int k = 0; k <= x; ++k) {
                trie[pt][0] += delta;
                if (y & 1) pt = pt << 1;
                else pt = pt << 1 | 1;
                y >>= 1;
            }
            trie[pt >> 1][1] += v;
        }
    }
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    input(); queries();

    #ifndef TEST
    while (true);
    #endif

    return 0;
}