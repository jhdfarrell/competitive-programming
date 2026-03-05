#include <iostream>
#include <vector>
#include <algorithm>
#include <set>
using namespace std;

typedef long long ll;

constexpr bool local = false;
constexpr bool fio = false;

constexpr int maxn = 100010;

vector<pair<int, int>> planes1, planes2;

int n, pool1[maxn], pool2[maxn];

void getpool(vector<pair<int, int>> &planes, int pool[]) {
    set<pair<int, int>> st;
    for (auto i : planes)
        st.insert(i);
    for (int i = 1; i <= n; ++i) {
        int x = 0;
        auto it = st.lower_bound({ x, 0 });
        while (it != st.end()) {
            ++pool[i];
            auto cpy = it;
            it = st.lower_bound({ it->second, 0 });
            st.erase(cpy);
        }
    }
    for (int i = 1; i <= n; ++i)
        pool[i] += pool[i - 1];
}

int main() {
    if (local && fio) {
        ios::sync_with_stdio(0);
        cin.tie(0), cout.tie(0);
        freopen("airport/airport3.in", "r", stdin);
        freopen("airport/my.out", "w", stdout);
    }

    int m1, m2;
    
    cin >> n >> m1 >> m2;
    planes1.resize(m1);
    for (int i = 0; i < m1; ++i)
        cin >> planes1[i].first >> planes1[i].second;
    planes2.resize(m2);
    for (int i = 0; i < m2; ++i)
        cin >> planes2[i].first >> planes2[i].second;

    getpool(planes1, pool1);
    getpool(planes2, pool2);

    int ans = 0;
    for (int i = 0; i <= n; ++i)
        ans = max(pool1[i] + pool2[n - i], ans);
    cout << ans;

    if (local && !fio)while (true);
    return 0;
}