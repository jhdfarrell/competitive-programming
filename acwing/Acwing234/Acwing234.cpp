#include <iostream>
#include <algorithm>
#include <cmath>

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

#define int ll

constexpr int maxn = 1010;

int N, K, L;
pair<int, int> arr[maxn];

void input() {
    for (int i = 1; i <= N; ++i)
        cin >> arr[i].first, arr[i].first *= 200;
    for (int i = 1; i <= N; ++i)
        cin >> arr[i].second;
}

bool myCmp(const pair<int, int> &a, const pair<int, int> &b) {
    return a.first - a.second * L > b.first - b.second * L;
}
bool check(const int L) {
    ::L = L;
    sort(arr + 1, arr + N + 1, myCmp);
    int sum = 0;
    for (int i = 1; i <= N - K; ++i)
        sum += arr[i].first - arr[i].second * L;
    return sum >= 0;
}
int dichotomy() {
    int lt = 1, rt = 100, mid;
    while (lt <= rt) {
        mid = lt + rt >> 1;
        if (check((mid << 1) - 1))
            lt = mid + 1;
        else rt = mid - 1;
    }
    return lt - 1;
}

signed main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif
    
    // type in your program here
    while (true) {
        cin >> N >> K;
        if (!N) break;
        input();
        cout << dichotomy() << '\n';
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}