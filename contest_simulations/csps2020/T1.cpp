#include <iostream>
#include <cstdio>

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

constexpr int maxn = 200010;
constexpr int reg_n_day_of_month[13] = { 0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
constexpr int irreg_n_day_of_month[13] = { 0, 31, 29, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };

int ln_bef, ln_aft, dmy_bef[maxn][3], dmy_aft[maxn][3];

void preprocess() {
    bool reg = false;
    int cur_year = 0, cur_month = 1, cur_day = 0;
    for (int i = 0; true; ++i) {
        ++cur_day;
        if (reg ? (cur_day > reg_n_day_of_month[cur_month]) : (cur_day > irreg_n_day_of_month[cur_month])) {
            ++cur_month, cur_day = 1;
            if (cur_month > 12) {
                ++cur_year, cur_month = 1, cur_day = 1;
                reg = (cur_year % 4 != 0);
            }
        }
        if (cur_year == 400) {
            ln_bef = i;
            break;
        }
        dmy_bef[i][0] = cur_day, dmy_bef[i][1] = cur_month, dmy_bef[i][2] = cur_year;
    }

    reg = true;
    cur_year = -18, cur_month = 10, cur_day = 14;
    for (int i = 0; true; ++i) {
        ++cur_day;
        if (reg ? (cur_day > reg_n_day_of_month[cur_month]) : (cur_day > irreg_n_day_of_month[cur_month])) {
            ++cur_month, cur_day = 1;
            if (cur_month > 12) {
                ++cur_year, cur_month = 1, cur_day = 1;
                reg = ((cur_year % 4) || !(cur_year % 100) && (cur_year % 400));
            }
        }
        if (cur_year == 382 && cur_month == 10 && cur_day == 15) {
            ln_aft = i;
            break;
        }
        dmy_aft[i][0] = cur_day, dmy_aft[i][1] = cur_month, dmy_aft[i][2] = cur_year;
    }
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    // freopen("julian/julian3.in", "r", stdin);
    // freopen("julian/my.out", "w", stdout);
    preprocess();
    constexpr ll div = (4712 / 4 + 1580 / 4) * (366 + 365 * 3) + 365 * 2 + 31 + 28 + 31 + 30 + 31 + 30 + 31 + 31 + 30 + 4;
    int Q; cin >> Q;
    ll n;
    while (Q--) {
        cin >> n;
        int day, month;
        ll year;
        day = dmy_bef[n % ln_bef][0], month = dmy_bef[n % ln_bef][1];
        year = -4713 + 400 * (n / ln_bef) + dmy_bef[n % ln_bef][2];
        if (year >= 0) ++year;
        if (year < 1582 || year == 1582 && month < 10 || year == 1582 && month == 10 && day <= 4) {
            if (year > 0)
                cout << day << ' ' << month << ' ' << year << '\n';
            else cout << day << ' ' << month << ' ' << -year << " BC\n";
        } else {
            n -= div + 1;
            day = dmy_aft[n % ln_aft][0], month = dmy_aft[n % ln_aft][1];
            year = 1600 + 400 * (n / ln_aft) + dmy_aft[n % ln_aft][2];
            cout << day << ' ' << month << ' ' << year << '\n';
        }
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}