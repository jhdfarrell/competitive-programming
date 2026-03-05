#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;

// #define FIO
constexpr bool submit = true;

constexpr int maxn = 100010;
constexpr ll inf = 0x3f3f3f3f3f3f3f3f;
constexpr int inf_int = 0x3f3f3f3f;

class SegTree {
    #define TX nodes[x]
    #define LC nodes[x<<1]
    #define RC nodes[x<<1|1]
private:
    struct Node {
        int l, r, mn, mx, mn0, mx0;
        bool lez, gez;
    } nodes[maxn << 2];
    void update(int x) {
        TX = { LC.l,RC.r,min(LC.mn,RC.mn),max(LC.mx,RC.mx),min(LC.mn0, RC.mn0),max(LC.mx0, RC.mx0),(LC.lez || RC.lez),(LC.gez || RC.gez) };
    }
    constexpr Node combine(const Node &a, const Node &b) {
        return { a.l,b.r,min(a.mn,b.mn),max(a.mx,b.mx),min(a.mn0, b.mn0),max(a.mx0, b.mx0),(a.lez || b.lez),(a.gez || b.gez) };
    }
public:
    void construct(int x, int L, int R, int arr[]) {
        if (L == R) {
            TX = { L,R,arr[L],arr[L],(arr[L] >= 0 ? arr[L] : inf_int),(arr[L] <= 0 ? arr[L] : -inf_int),(arr[L] <= 0),(arr[L] >= 0) };
            return;
        }
        const int mid = L + R >> 1;
        construct(x << 1, L, mid, arr);
        construct(x << 1 | 1, mid + 1, R, arr);
        update(x);
    }
    Node query(int x, int L, int R) {
        if (L <= TX.l && TX.r <= R)
            return TX;
        if (LC.r >= L && RC.l <= R)
            return combine(query(x << 1, L, R), query(x << 1 | 1, L, R));
        else if (LC.r < L)
            return query(x << 1 | 1, L, R);
        else return query(x << 1, L, R);
    }
} treeA, treeB;

int n, m, A[maxn], B[maxn];

int main() {
    if (submit) {
        ios::sync_with_stdio(0);
        cin.tie(0), cout.tie(0);
    }
    #ifdef FIO
    if (!submit) {
        freopen("./game/game4.in", "r", stdin);
        freopen("./game/my.out", "w", stdout);
    }
    #endif

    int q;
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
        cin >> A[i];
    for (int i = 1; i <= m; ++i)
        cin >> B[i];
    treeA.construct(1, 1, n, A);
    treeB.construct(1, 1, m, B);

    int l1, r1, l2, r2;
    while (q--) {
        cin >> l1 >> r1 >> l2 >> r2;
        const auto as = treeA.query(1, l1, r1);
        const auto bs = treeB.query(1, l2, r2);
        ll ans = -inf;
        if (as.lez) {
            if (!bs.gez) {
                ans = max((ll)as.mn * bs.mx0, ans);
            } else {
                // if ((ll)as.mx0 * (ll)bs.mx > 0) {
                //     cout << as.mx0 << ',' << bs.mx << '\n';
                //     return 0;
                // }
                ans = max((ll)as.mx0 * (ll)bs.mx, ans);
            }
        }
        if (as.gez) {
            if (!bs.lez) {
                ans = max((ll)as.mx * bs.mn0, ans);
            } else {
                // if ((ll)as.mn0 * (ll)bs.mn > 0) {
                //     cout << as.mn0 << ' ' << bs.mn << '\n';
                //     return 0;
                // }
                ans = max((ll)as.mn0 * bs.mn, ans);
            }
        }
        cout << ans << '\n';
    }

    #ifndef FIO
    while (!submit);
    #endif
    return 0;
}