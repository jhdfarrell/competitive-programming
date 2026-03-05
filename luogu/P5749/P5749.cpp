#include <iostream>
#include <vector>
#define reg register

using namespace std;

typedef long long ll;

constexpr int maxn = 200002;

struct TreeArr {
#define lowbit(x) ((x)&-(x))
    int arr[maxn] = {};
    inline void add(reg int i, reg int x) {
        for (; i < maxn; i += lowbit(i))
            arr[i] += x;
    }
    inline int query(reg int i) {
        reg int rtn = 0;
        for (; i; i -= lowbit(i))
            rtn += arr[i];
        return rtn;
    }
};

struct ListE {
    int org, size;
    ListE *last, *next;
};

ListE list_pool[maxn];
int vis[maxn];
int cur[maxn];
vector<ListE*> p_shoes[maxn];
vector<ListE*> n_shoes[maxn];

int main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
#endif

    reg int n;
    cin >> n;
    n <<= 1;
    for (reg int i = 1, tmp; i <= n; ++i) {
        cin >> tmp;
        
        list_pool[i].org = i;
        list_pool[i].size = tmp;
        list_pool[i].last = &list_pool[i - 1];
        list_pool[i].next = &list_pool[i + 1];
        
        if (tmp > 0) {
            p_shoes[tmp].push_back(&list_pool[i]);
        } else {
            n_shoes[-tmp].push_back(&list_pool[i]);
        }
    }

    TreeArr tree;
    reg ListE *i, *j;
    reg int sz;
    reg ll ans = 0;
    for (i = list_pool + 1; i != list_pool + 1 + n; i = i->next) {
#ifdef DEBUG
        cout << i->org << ' ';
#endif
        if (vis[i->org])
            continue;
        sz = i->size;
        if (sz > 0) {
            j = n_shoes[sz][cur[sz]++];
            ans += (j->org + tree.query(j->org)) - (i->org + tree.query(i->org));
        } else {
            j = p_shoes[-sz][cur[-sz]++];
            ans += (j->org + tree.query(j->org)) - (i->org + tree.query(i->org)) - 1;
        }
#ifdef DEBUG
        cout << j->org << ' ';
#endif
        vis[i->org] = vis[j->org] = 1;
        tree.add(i->next->org, 1);
        tree.add(j->last->org + 1, -1);
        j->last->next = j->next;
        j->next->last = j->last;
#ifdef DEBUG
        cout << '\n';
#endif
    }

    cout << ans;

#ifndef ONLINE_JUDGE
    main();
#endif

    return 0;
}