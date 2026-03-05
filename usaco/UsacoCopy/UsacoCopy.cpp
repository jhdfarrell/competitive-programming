#include <iostream>
#include <fstream>
#include <vector>
#include <set>
#include <algorithm>

using namespace std;
typedef long long ll;

int n;
double x;
struct Point { ll x, y; int segindex; };
struct Segment { Point p, q; int index; };

constexpr bool operator<(const Point p1, const Point p2) { return p1.x == p2.x ? p1.y < p2.y : p1.x < p2.x; }

inline int sign(const ll x) { if (x == 0) return 0; else return x < 0 ? -1 : 1; }
int operator*(Point p1, Point p2) { return sign(p1.x * p2.y - p1.y * p2.x); }
Point operator-(Point p1, Point p2) { return { p1.x - p2.x, p1.y - p2.y }; }
bool isect(Segment &s1, Segment &s2) {
    Point &p1 = s1.p, &q1 = s1.q, &p2 = s2.p, &q2 = s2.q;
    return ((q2 - p1) * (p1 - p1)) * ((q1 - p1) * (p2 - p1)) >= 0 && ((q1 - p2) * (q2 - p2)) * ((q2 - p2) * (p1 - p2)) >= 0;
}

double eval(Segment s) {
    if (s.p.x == s.q.x) return s.p.y;
    return s.p.y + (s.q.y - s.p.y) * (x - s.p.x) / (s.q.x - s.p.x);
}
bool operator<(Segment s1, Segment s2) { return s1.index != s2.index && eval(s1) < eval(s2); }
bool operator==(Segment s1, Segment s2) { return s1.index == s2.index; }

int main(void) {
    ifstream fin("cowjump.in");
    vector<Segment> S;
    vector<Point> P;

    fin >> n;
    for (int i = 0; i < n; ++i) {
        Segment s;
        fin >> s.p.x >> s.p.y >> s.q.x >> s.q.y;
        s.index = s.p.segindex = s.q.segindex = i;
        S.push_back(s);
        P.push_back(s.p); P.push_back(s.q);
    }
    sort(P.begin(), P.end());
    set<Segment> active;
    int ans1, ans2;
    for (int i = 0; i < (n << 1); ++i) {
        ans1 = P[i].segindex; x = P[i].x;
        auto it = active.find(S[ans1]);
        if (it != active.end()) {
            auto after = it, before = it; ++after;
            if (before != active.begin() && after != active.end()) {
                --before;
                if (isect(S[before->index], S[after->index]))
                    { ans1 = before->index; ans2 = after->index; break; }
            }
            active.erase(it);
        } else {
            auto it = active.lower_bound(S[ans1]);
            if (it != active.end() && isect(S[it->index], S[ans1])) { ans2 = it->index; break; }
            
        }
    }
}