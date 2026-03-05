#include <fstream>

// #ifndef ONLINE_JUDGE
// #define ONLINE_JUDGE
// #endif

#ifdef ONLINE_JUDGE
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

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    ifstream in1("call/call2.ans");
    ifstream in2("call/my.out");
    ll a, b, cnt = 0;
    while (in1 >> a) {
        ++cnt;
        in2 >> b;
        if (a != b)
            while (1);
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}