#include <cstdio>
#include <algorithm>
#include <vector>
using namespace std;

constexpr bool submit = true;
bool fio = false;

typedef long long ll;
constexpr int maxn = 200010, mlg = 64;

int n, q;
ll sum_pow2[maxn], a[maxn], sum_a, W;

struct TreeArray {
    ll arr[maxn];
    constexpr int lowbit(int x) { return x & -x; }
    void add(int x, ll d) {
        for (; x < maxn; x += lowbit(x))
            arr[x] += d;
    }
    ll query(int x) {
        ll rtn = 0;
        for (; x; x -= lowbit(x))
            rtn += arr[x];
        return rtn;
    }
} tree1, tree2;

int binaryJump(const TreeArray &tree1, const TreeArray &tree2, const int exp, ll lim) {
    int cur = 0;
    ll accu1 = 0LL, accu2 = 0LL;
    for (int k = 17; ~k; --k) {
        const int ncur = cur + (1 << k);
        const ll prog = ((ncur + 1) * (accu1 + tree1.arr[ncur]) - (accu2 + tree2.arr[ncur]) << exp);
        if (ncur >= n) continue;
        if (prog < lim)
            cur = ncur, accu1 += tree1.arr[ncur], accu2 += tree2.arr[ncur];
    }
    return cur;
}

void read(int &rtn) {
    char c = getchar();
    rtn = 0;
    while (c < '0' || c > '9')
        c = getchar();
    while (c >= '0' && c <= '9')
        rtn = (rtn << 3) + (rtn << 1) + c - 48, c = getchar();
}

void read(ll &rtn) {
    char c;
    rtn = 0LL;
    while (c < '0' || c > '9')
        c = getchar();
    while (c >= '0' && c <= '9')
        rtn = (rtn << 3) + (rtn << 1) + c - 48, c = getchar();
}

int main() {
    // fio = true;
    if (fio && !submit) {
        freopen("./wxyt/wxyt4.in", "r", stdin);
        freopen("./wxyt/my.out", "w", stdout);
    }
    
    for (int i = 0; i < mlg; ++i)
        sum_pow2[i] = (1LL << i) - 1;
    
    read(n), read(q), read(W);
    sum_a = 0LL;
    for (int i = 1; i <= n; ++i) {
        read(a[i]);
        sum_a += a[i];
        tree1.add(i, a[i]), tree1.add(i + 1, -a[i]);
        tree2.add(i, (ll)a[i] * i), tree2.add(i + 1, (ll)-a[i] * (i + 1));
    }
    
    int cur_round = 0;
    ll cur_w = W;
    for (int finished_round = 0; cur_w > 0; ++finished_round) {
        for (int i = 1; i <= n; ++i) {
            const ll cur_a = a[i] << finished_round;
            if ((cur_w -= cur_a) <= 0LL)
                break;
            if (i == n) ++cur_round;
        }
    }
    
    int l, r, d;
    while (q--) {
        read(l), read(r), read(d);
        sum_a += ll(r - l + 1) * d;
        tree1.add(l, d), tree1.add(r + 1, -d);
        tree2.add(l, (ll)d * l), tree2.add(r + 1, (ll)-d * (r + 1));
        
        int lt = 1, rt = cur_round, mid;
        while (lt <= rt) {
            mid = lt + rt >> 1;
            if (sum_a * sum_pow2[mid] < W)
                lt = mid + 1;
            else rt = mid - 1;
        }
        cur_round = lt - 1;
        
        ll lft_w = W - sum_a * sum_pow2[cur_round];
        int rem = binaryJump(tree1, tree2, cur_round, lft_w);   
        
        printf("%lld\n", (ll)n * cur_round + rem);
    }

    if (!submit && !fio) while (1);
    return 0;
}