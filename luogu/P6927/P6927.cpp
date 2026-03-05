#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
// #define int ll

inline ll binarySearch(ll lt, ll rt, function<bool(ll)> &&check) {
    while (lt <= rt) {
        const ll mid = lt + rt >> 1LL;
        // cout << lt << ' ' << rt << ' ' << mid << '\n';
        if (check(mid))
            rt = mid - 1;
        else lt = mid + 1;
    }
    return rt + 1;
}

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int n;
    cin >> n;
    struct Hardrive {
        int cap, form;
    };
    vector<Hardrive> pos_hards;
    vector<Hardrive> neg_hards;
    pos_hards.emplace_back((Hardrive){ 0, 0 });
    neg_hards.emplace_back((Hardrive){ 0, 0 });
    for (int i = 1, cap, form; i <= n; ++i) {
        cin >> cap >> form;
        if (form > cap)
            pos_hards.emplace_back((Hardrive){ cap, form });
        else neg_hards.emplace_back((Hardrive){ cap, form });
    }
    sort(++pos_hards.begin(), pos_hards.end(), [](const Hardrive &a, const Hardrive &b){ return a.cap < b.cap; });
    sort(++neg_hards.begin(), neg_hards.end(), [](const Hardrive &a, const Hardrive &b){ return a.form > b.form; });
    
    auto check = [&pos_hards, &neg_hards](const ll initial_ext) -> bool {
        ll ext = initial_ext;
        for (int i = 1; i < pos_hards.size(); ++i) {
            const int cap = pos_hards[i].cap, form = pos_hards[i].form;
            if (cap > ext) return false;
            ext += (form - cap);
        }
        for (int i = 1; i < neg_hards.size(); ++i) {
            const int cap = neg_hards[i].cap, form = neg_hards[i].form;
            if (cap > ext) return false;
            ext += (form - cap);
            if (ext < 0) return false;
        }
        return true;
    };

    const ll ans = binarySearch(0LL, 0x3f3f3f3f3f3f3f3fLL, check);
    // const ll ans = binarySearch(0LL, 10LL, check);
    cout << ans << '\n';

    return 0;
}
