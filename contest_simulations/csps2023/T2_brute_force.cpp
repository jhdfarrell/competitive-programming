#include <iostream>
#include <vector>
using namespace std;

#define TEST

typedef long long ll;

void read(int &rtn) {
    char c = getchar();
    bool rev = false;
    rtn = 0;
    while (c < '0' || c > '9')
        rev |= (c == '-'), c = getchar();
    while (c >= '0' && c <= '9')
        rtn = (rtn << 3) + (rtn << 1) + c - 48, c = getchar();
    if (rev) rtn = -rtn;
}
void read(ll &rtn) {
    char c = getchar();
    bool rev = false;
    rtn = 0LL;
    while (c < '0' || c > '9')
        rev |= (c == '-'), c = getchar();
    while (c >= '0' && c <= '9')
        rtn = (rtn << 3) + (rtn << 1) + c - 48, c = getchar();
    if (rev) rtn = -rtn;
}

constexpr int maxn = 2000010, maxc = 26;

int top, str[maxn], app[maxn], cnt[maxc], fst[maxc], scd[maxc];
pair<int, vector<bool>> stk[maxn];

constexpr ll countSub(int ln) { return ll(1 + ln) * ln >> 1; }

int n;
ll ans;

ll countSub(vector<bool> &vec) {
    ll rtn = 0LL;
    int n = vec.size();
    for (int i = 0; i < n; ++i)
        if (vec[i])
            rtn += n - i;
    return rtn;
}

bool runStack(int beg, int ed) {
    stk[0].first = -1, top = 0;
    for (int i = beg; i < ed; ++i) {
        if (top && str[i] == str[stk[top].first]) {
            --top;
        } else stk[++top].first = i;
    }
    return !top;
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    #else
    ios::sync_with_stdio(1);
    #endif

    char c;
    read(n);
    do c = getchar();
    while (c < 'a' || c > 'z');
    for (int i = 0; i < maxc; ++i)
        fst[i] = scd[i] = n;
    for (int i = 0; i < n; ++i) {
        str[i] = c;
        if (fst[c - 'a'] == n) fst[c - 'a'] = i;
        else if (scd[c - 'a'] == n) scd[c - 'a'] = i;
        app[i] = ++cnt[c - 'a'];
        if (i < n - 1)
            c = getchar();
    }

    ans = 0LL;
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j <= n; ++j)
            if (runStack(i, j))
                ++ans;
    printf("%lld", ans);

    #ifndef TEST
    while (1);
    #endif
    return 0;
}