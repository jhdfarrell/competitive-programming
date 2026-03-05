#include <iostream>
#include <string>

#ifdef ONLINE_JUDGE
#define TEST
#else
#define TEST
#endif

typedef long long ll;

using namespace std;

constexpr int maxn = 100005;

bool ex[18][18];
int n, m;
string sa, sb;

inline void input() {
    cin >> sa >> sb;
    n = sa.length();
    m = sb.length();
}

inline void preProcess() {
    for (char c1 = 'a'; c1 <= 'r'; ++c1) {
        for (char c2 = c1; c2 <= 'r'; ++c2) {
            ex[c1 - 'a'][c2 - 'a'] = true;
            int n_c1[2] = {}, n_c2[2] = {};
            string na = "", nb = "";
            for (int i = 0; i < n; ++i)
                if (sa[i] == c1 || sa[i] == c2)
                    na += sa[i];
            for (int i = 0; i < m; ++i)
                if (sb[i] == c1 || sb[i] == c2)
                    nb += sb[i];
            ex[c1 - 'a'][c2 - 'a'] = (na == nb);
        }
    }
}

inline void queries() {
    int Q;
    string query;
    cin >> Q;
    while (Q--) {
        cin >> query;
        bool ans = true;
        for (int i = 0; ans && i < query.length(); ++i)
            for (int j = i; ans && j < query.length(); ++j)
                if (!ex[query[i] - 'a'][query[j] - 'a'])
                    ans = false;
        cout << (ans ? 'Y' : 'N');
    }
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif
    
    // type in your program here
    input();
    preProcess();
    queries();

    #ifndef TEST
    while (true);
    #endif

    return 0;
}