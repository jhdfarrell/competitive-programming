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

constexpr int maxn = 100010;
constexpr int mlg = 20;

bool myfixed[maxn];
int N, M, C, c[maxn];
pair<int, int> ha[maxn];

int h[maxn], a[maxn];

class STSheet {
private:
    int st[mlg][maxn];
    int lowbit(int x) {
        return x & -x;
    }
    int lg2(int x) {
        int rtn = 0;
        for (; x; x >>= 1)
            ++rtn;
        return rtn - 1;
    }
public:
    void init() {
        for (int i = 1; i <= N; ++i)
            st[0][i] = c[i];
        for (int k = 1; k < mlg; ++k)
            for (int i = 1; i <= N; ++i)
                st[k][i] = max(st[k - 1][i], st[k - 1][min(i + (1 << k - 1), N)]);
    }
    int query(const int l, const int r) {
        if (l > r) return 0;
        const int k = lg2(r - l + 1);
        return max(st[k][l], st[k][r - (1 << k) + 1]);
    }
}st;

void input() {
    cin >> N >> M >> C;
    for (int i = 1; i <= N; ++i) {
        cin >> c[i];
        if (c[i]) myfixed[i] = true;
        else myfixed[i] = false, c[i] = 1;
    }
    for (int i = 1; i <= M; ++i)
        cin >> ha[i].first >> ha[i].second;
}

void preproc() {
    sort(ha + 1, ha + M + 1);
    for (int i = 1; i <= M; ++i)
        h[i] = ha[i].second, a[i] = ha[i].first;
    st.init();
}

bool iterateBackward(const int lt, const int rt, const int targ) {
    for (int i = rt; i >= lt; --i)
        if (!myfixed[i]) {
            c[i] = targ;
            return true;
        }
    return false;
}
bool solve() {
    int maxa = 0;
    for (int i = 1; i <= M; ++i) {
        if (h[i] == h[i - 1])
            continue;
        if (a[i] < h[i - 1])
            return false;
        
        for (int j = a[i - 1] + 1; j <= a[i]; ++j)
            maxa = max(c[j], maxa);
        
        const int interv_max = st.query(a[i] + 1, h[i] - 1);
        if (interv_max > maxa)
            if (!iterateBackward(max(h[i - 1], 1), a[i], interv_max))
                return false;
            else maxa = interv_max;

        if (c[h[i]] <= maxa) {
            if (myfixed[h[i]])
                return false;
            c[h[i]] = maxa + 1;
            if (c[h[i]] > C)
                return false;
        }
    }
    return true;
}

void output() {
    for (int i = 1; i < N; ++i)
        cout << c[i] << ' ';
    cout << c[N] << '\n';
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif
    
    // type in your program here
    int T;
    cin >> T;
    while (T--) {
        input();
        preproc();
        if (solve())
            output();
        else cout << "-1\n";
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}