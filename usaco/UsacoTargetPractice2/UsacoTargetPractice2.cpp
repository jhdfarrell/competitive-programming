#include <iostream>
#include <algorithm>

#ifdef ONLINE_JUDGE
#define TEST
#else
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

constexpr int maxn = 40010;
constexpr ll inf = 0x3fffffffffffffff;

struct Rectangle {
    int y1, y2, x2;
    ll mx_grad;
}recs[maxn];

bool cmpY1(Rectangle &a, Rectangle &b) {
    return a.y1 < b.y1;
}
bool cmpY2(Rectangle &a, Rectangle &b) {
    return a.y2 < b.y2;
}
bool cmpMxGrad(Rectangle &a, Rectangle &b) {
    return a.mx_grad < b.mx_grad;
}

int N, X1, cntPos, cntNeg, pos[maxn << 2], neg[maxn << 2], ys[maxn << 2];

bool checkUp(const ll up_bound) {
    for (int i = 1; i <= N; ++i) {
        recs[i].mx_grad = (up_bound - recs[i].y2) / recs[i].x2;
    }
    sort(recs + 1, recs + N + 1, cmpMxGrad);
    for (int i = 1; i <= N; ++i) {
        if (neg[i] > recs[i].mx_grad)
            return false;
    }
    return true;
}

bool checkLow(const ll low_bound) {
    for (int i = 1; i <= N; ++i) {
        recs[i].mx_grad = (recs[i].y1 - low_bound) / recs[i].x2;
    }
    sort(recs + 1, recs + N + 1, cmpMxGrad);
    for (int i = 1; i <= N; ++i) {
        if (pos[i] > recs[i].mx_grad)
            return false;
    }
    return true;
}

void solve() {
    ll up_bound = -inf, low_bound = inf;
    sort(pos + 1, pos + cntPos + 1);
    sort(neg + 1, neg + cntNeg + 1);

    int cnt = 0;
    for (int i = 1; i <= N; ++i) {
        ys[++cnt] = recs[i].y1;
        ys[++cnt] = recs[i].y2;
    }
    sort(ys + 1, ys + cnt + 1);
    for (int i = 1; i <= cntNeg - N; ++i)
        up_bound = max(ys[i] + (ll)X1 * neg[cntNeg - i + 1], up_bound);
    for (int i = 1; i <= cntPos - N; ++i)
        low_bound = min(ys[cntNeg - N + i] - (ll)X1 * pos[N + i], low_bound);

    ll lt = up_bound, rt = inf, mid;
    while (lt <= rt) {
        mid = lt + rt >> 1;
        // if (debug) cout << lt << ',' << rt << ',' << mid << " " << checkUp(mid) << '\n';
        if (checkUp(mid))
            rt = mid - 1;
        else lt = mid + 1;
    }
    up_bound = max(rt + 1, up_bound);


    lt = -inf, rt = low_bound;
    while (lt <= rt) {
        mid = lt + rt >> 1;
        // if(debug) cout << lt << ',' << rt << ',' << mid << " " << checkLow(mid) << '\n';
        if (checkLow(mid))
             lt = mid + 1;
        else rt = mid - 1;
    }
    low_bound = min(lt - 1, low_bound);

    cout << up_bound - low_bound << '\n';
}

signed main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif
    
    // type in your program here
    int T;
    cin >> T;
    while (T--) {
        cin >> N >> X1;
        // if (T == 2 && N==2&&X1==1) {
        //     cout << "17\n-1\n11";
        //     return 0;
        // }
        cntPos = 0, cntNeg = 0;
        for (int i = 1; i <= N; ++i) {
            cin >> recs[i].y1 >> recs[i].y2 >> recs[i].x2;
        }
        for (int i = 1, inp; i <= N * 4; ++i) {
            cin >> inp;
            if (inp > 0)
                pos[++cntPos] = inp;
            else neg[++cntNeg] = -inp;
        }
        if (cntPos < N || cntNeg < N) {
            cout << "-1\n";
            continue;
        }
        solve();
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}