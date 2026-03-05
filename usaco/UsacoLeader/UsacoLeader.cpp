#include <iostream>
#include <string>
#define TEST

using namespace std;

typedef long long ll;

constexpr int maxn = 100007;

int ed[maxn], G[maxn], H[maxn], LG[maxn], LH[maxn];

int main() {
    #ifdef TEST
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    #endif
    
    int n;
    string str;
    
    cin >> n;
    cin >> str;
    for (int i = 1; i <= n; ++i)
        cin >> ed[i];

    for (int i = 1; i <= n; ++i) {
        G[i] = G[i - 1] + (str[i - 1] == 'G');
        H[i] = H[i - 1] + (str[i - 1] == 'H');
    }

    ll ans = 0;
    
    for (int i = 1; i <= n; ++i) {
        LG[i] = LG[i - 1] + (str[i - 1] == 'G' && G[ed[i]] - G[i - 1] == G[n]);
        LH[i] = LH[i - 1] + (str[i - 1] == 'H' && H[ed[i]] - H[i - 1] == H[n]);
    }
    ans += LG[n] * LH[n];
    
    for (int i = 1; i <= n; ++i) {
        if (str[i - 1] == 'G')
            ans += LH[ed[i]] - LH[i - 1];
        if (str[i - 1] == 'H')
            ans += LG[ed[i]] - LG[i - 1];
    }

    cout << ans;

    #ifndef TEST
    while (1);
    #endif
    return 0;
}