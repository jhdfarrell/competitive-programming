#include <iostream>
using namespace std;

typedef long long ll;

constexpr bool local = true;
constexpr bool fio = false;

int main() {
    if (!local) {
        ios::sync_with_stdio(0);
        cin.tie(0), cout.tie(0);
    }
    if (local && fio) {
        freopen(".in", "r", stdin);
        freopen(".out", "w", stdout);
    }

    
    
    if (local && !fio)while (true);
    return 0;
}