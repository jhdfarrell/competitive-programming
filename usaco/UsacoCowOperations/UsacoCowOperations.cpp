#include <iostream>
#include <string>

#ifdef ONLINE_JUDGE
#define TEST
#else
#define TEST
#endif

typedef long long ll;

using namespace std;

constexpr int maxn = 200005;

struct Spechar {
    char c;
    Spechar() {}
    Spechar(char c) : c(c) {}
    constexpr bool operator==(const Spechar &oth) const {
        return c == oth.c;
    }
    inline Spechar operator^(const Spechar &oth) const {
        return Spechar(c ^ oth.c);
    }
    inline Spechar operator+(const Spechar &oth) const {
        return *this == oth ? Spechar(' ') : c == ' ' || oth == ' ' ? *this ^ oth ^ ' ' : *this ^ oth ^ 'C' ^ 'O' ^ 'W';
    }
    inline Spechar operator-(const Spechar &oth) const {
        return *this == oth ? Spechar(' ') : c == ' ' || oth == ' ' ? *this ^ oth ^ ' ' : *this ^ oth ^ 'C' ^ 'O' ^ 'W';
    }
};

Spechar str[maxn], pres[maxn];

int n;

inline void input() {
    string inp;
    cin >> inp;
    for (char c : inp)
        str[n++] = c;
}

inline void preProcess() {
    pres[0] = str[0];
    for (int i = 1; i < n; ++i)
        pres[i] = pres[i - 1] + str[i];
}

inline void queries() {
    int Q, l, r;
    cin >> Q;
    while (Q--) {
        cin >> l >> r;
        cout << (pres[r - 1] - (l > 1 ? pres[l - 2] : ' ') == 'C' ? 'Y' : 'N');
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