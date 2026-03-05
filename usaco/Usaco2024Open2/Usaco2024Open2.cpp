#include <iostream>
#include <algorithm>
#include <cstring>
#include <cmath>
#include <unordered_map>
#include <vector>

// #define TEST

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

struct Post {
    int x, y, orig;
}pts[maxn];
unordered_map<int,vector<Post>> xs, ys;

int n, p;
int adj[maxn], ord[maxn];
ll tot_dis, dis[maxn];
vector<Post> ords;
int diff[maxn << 1];

constexpr bool cmpX(const Post &a, const Post &b) {
    return a.x < b.x;
}
constexpr bool cmpY(const Post &a, const Post &b) {
    return a.y < b.y;
}
constexpr ll dist(const Post a, const Post b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

bool vis[maxn];
int cnt = 0;
void dfs(const int ind) {
    if(debug)cout << ind << '\n';
    if (vis[ind])
        return;
    vis[ind] = true;
    ord[ind] = ++cnt;
    ords.push_back(pts[ind]);

    auto x_it = lower_bound(xs[pts[ind].x].begin(), xs[pts[ind].x].end(), pts[ind], cmpY);
    auto y_it = lower_bound(ys[pts[ind].y].begin(), ys[pts[ind].y].end(), pts[ind], cmpX);
    const auto x_lst = --x_it;
    const auto x_nxt = ++++x_it;
    const auto y_lst = --y_it;
    const auto y_nxt = ++++y_it;
    bool flag = true;
    if (x_lst >= xs[pts[ind].x].begin())
        --adj[x_lst->orig];
    if (x_nxt < xs[pts[ind].x].end())
        --adj[x_nxt->orig];
    if (y_lst >= ys[pts[ind].y].begin())
        --adj[y_lst->orig];
    if (y_nxt < ys[pts[ind].y].end())
        --adj[y_nxt->orig];
    if (x_lst >= xs[pts[ind].x].begin() && (!vis[x_lst->orig] && adj[x_lst->orig] == 1 || x_lst->orig == 0 && adj[x_lst->orig] == 0))
        dfs(x_lst->orig), flag = false;
    else if (x_nxt < xs[pts[ind].x].end() && (!vis[x_nxt->orig] && adj[x_nxt->orig] == 1 || x_nxt->orig == 0 && adj[x_nxt->orig] == 0))
        dfs(x_nxt->orig), flag = false;
    else if (y_lst >= ys[pts[ind].y].begin() && (!vis[y_lst->orig] && adj[y_lst->orig] == 1 || y_lst->orig == 0 && adj[y_lst->orig] == 0))
        dfs(y_lst->orig), flag = false;
    else if (y_nxt < ys[pts[ind].y].end() && (!vis[y_nxt->orig] && adj[y_nxt->orig] == 1 || y_nxt->orig == 0 && adj[y_nxt->orig] == 0))
        dfs(y_nxt->orig), flag = false;
    if (flag) {
        if (x_lst >= xs[pts[ind].x].begin() && (!vis[x_lst->orig] && !(adj[x_lst->orig] & 1) || (x_lst->orig == 0 && adj[x_lst->orig] == 0)))
            dfs(x_lst->orig), flag = false;
        else if (x_nxt < xs[pts[ind].x].end() && (!vis[x_nxt->orig] && !(adj[x_lst->orig] & 1) || (x_nxt->orig == 0 && adj[x_nxt->orig] == 0)))
            dfs(x_nxt->orig), flag = false;
        else if (y_lst >= ys[pts[ind].y].begin() && (!vis[y_lst->orig] && !(adj[x_lst->orig] & 1) || (y_lst->orig == 0 && adj[y_lst->orig] == 0)))
            dfs(y_lst->orig), flag = false;
        else if (y_nxt < ys[pts[ind].y].end() && (!vis[y_nxt->orig] && !(adj[x_lst->orig] & 1) || (y_nxt->orig == 0 && adj[y_nxt->orig] == 0)))
            dfs(y_nxt->orig), flag = false;
    }
}

pair<Post, Post> nearestPoints(const int x, const int y) {
    pair<Post, Post> rtn;
    bool foundFst = false;
    auto itx = lower_bound(xs[x].begin(), xs[x].end(), (Post){ x,y,0 }, cmpY);
    const auto lstx = --itx;
    const auto nxtx = ++itx;
    if (xs[x].begin() <= lstx && lstx < xs[x].end()) {
        if (!foundFst) {
            foundFst = true;
            rtn.first = *lstx;
        } else {
            rtn.second = *lstx;
            return rtn;
        }
    }
    if (xs[x].begin() <= nxtx && nxtx < xs[x].end()) {
        if (!foundFst) {
            foundFst = true;
            rtn.first = *nxtx;
        } else {
            rtn.second = *nxtx;
            return rtn;
        }
    }

    auto ity = lower_bound(ys[y].begin(), ys[y].end(), (Post){ x,y,0 }, cmpX);
    const auto lsty = --ity;
    const auto nxty = ++ity;
    if (ys[y].begin() <= lsty && lsty < ys[y].end()) {
        if (!foundFst) {
            foundFst = true;
            rtn.first = *lsty;
        } else {
            rtn.second = *lsty;
            return rtn;
        }
    }
    if (ys[y].begin() <= nxty && nxty < ys[y].end()) {
        if (!foundFst) {
            foundFst = true;
            rtn.first = *nxty;
        } else {
            rtn.second = *nxty;
            return rtn;
        }
    }
    return rtn;
}

inline void Swap(Post &n1, Post &n2) {
    swap(n1.x, n2.x);swap(n1.y, n2.y);swap(n1.orig, n2.orig);
}

inline ll distPlusSegs(int x1, int y1, int x2, int y2, Post n1, Post n2) {
    if (n1.orig == n2.orig)
        return min(dist({ x1,y1,0 }, { x2,y2,0 }), tot_dis - dist({ x1,y1,0 }, { x2,y2,0 }));
    ll ans = 0x7fffffffffffffff;
    if (ord[n1.orig] > ord[n2.orig])
        Swap(n1, n2), swap(x1, x2), swap(y1, y2);
    ll tmp = 0;
    if (dist((Post) { x1, y1, 0 }, ords[ord[n1.orig] + 1]) > dist(ords[ord[n1.orig]], ords[ord[n1.orig] + 1]))
        tmp -= dis[ord[n1.orig]] + dist((Post) { x1, y1, 0 }, n1);
    else tmp -= dis[ord[n1.orig]] - dist((Post) { x1, y1, 0 }, n1);
    if (dist((Post) { x2, y2, 0 }, ords[ord[n2.orig] - 1]) > dist(ords[ord[n1.orig]], ords[ord[n1.orig] - 1]))
        tmp += dis[ord[n2.orig]] - dist((Post) { x2, y2, 0 }, n2);
    else tmp += dis[ord[n2.orig]] + dist((Post) { x2, y2, 0 }, n2);
    ans = min(ans, tmp);
    ans = min(ans, tot_dis - ans);
    return ans;
}

inline void doDiff(int x1, int y1, int x2, int y2, Post &n1, Post &n2) {
    if (n1.orig == n2.orig) {
        if (dist({ x1,y1,0 }, { x2,y2,0 }) < tot_dis - dist({ x1,y1,0 }, { x2,y2,0 })) {
            ++diff[ord[n1.orig]], --diff[ord[n1.orig] + 1];
        } else {
            ++diff[1], --diff[ord[n1.orig] + 1];
        }
        return;
    }
    ll ans = 0x7fffffffffffffff;
    if (ord[n1.orig] > ord[n2.orig])
        swap(n1, n2), swap(x1, x2), swap(y1, y2);
    ll tmp = 0;
    bool x_behind = false, y_after = false, rev = false;
    if (dist((Post) { x1, y1, 0 }, ords[ord[n1.orig] + 1]) > dist(ords[ord[n1.orig]], ords[ord[n1.orig] + 1]))
        tmp -= dis[ord[n1.orig]] - dist((Post) { x1, y1, 0 }, n1);
    else tmp -= dis[ord[n1.orig]] + dist((Post) { x1, y1, 0 }, n1);
    if (dist((Post) { x2, y2, 0 }, ords[ord[n2.orig] - 1]) > dist(ords[ord[n1.orig]], ords[ord[n1.orig] - 1]))
        tmp += dis[ord[n2.orig]] + dist((Post) { x2, y2, 0 }, n2);
    else tmp += dis[ord[n2.orig]] - dist((Post) { x2, y2, 0 }, n2);
    ans = min(ans, tmp);
    if (tot_dis - ans < ans)
        rev = true;
    if (rev) {
        if (x_behind) {
            if (y_after) {
                ++diff[ord[n1.orig]];
                --diff[ord[n2.orig] + 1];
            } else {
                ++diff[ord[n1.orig]];
                --diff[ord[n2.orig]];
            }
        } else {
            if (y_after) {
                ++diff[ord[n1.orig] + 1];
                --diff[ord[n2.orig] + 1];
            } else {
                ++diff[ord[n1.orig] + 1];
                --diff[ord[n2.orig]];
            }
        }
    } else {
        if (x1 == n1.x && y1 == n1.y) x_behind = false;
        if (x2 == n2.x && y2 == n2.y) y_after = false;
        if (x_behind) {
            if (y_after) {
                ++diff[1];
                --diff[ord[n1.orig]];
                ++diff[ord[n2.orig] + 1];
            } else {
                ++diff[1];
                --diff[ord[n1.orig]];
                ++diff[ord[n2.orig]];
            }
        } else {
            if (y_after) {
                ++diff[1];
                --diff[ord[n1.orig] + 1];
                ++diff[ord[n2.orig] + 1];
            } else {
                ++diff[1];
                --diff[ord[n1.orig] + 1];
                ++diff[ord[n2.orig]];
            }
        }
    }
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif
    
    // type in your program here    
    cin >> n >> p;
    for (int i = 1, x, y; i <= p; ++i) {
        cin >> pts[i].x >> pts[i].y;
        pts[i].orig = i;
        xs[pts[i].x].push_back(pts[i]);
        ys[pts[i].y].push_back(pts[i]);
    }
    
    for (auto it = xs.begin(); it != xs.end(); ++it)
        sort((*it).second.begin(), (*it).second.end(), cmpY);
    for (auto it = ys.begin(); it != ys.end(); ++it)
        sort((*it).second.begin(), (*it).second.end(), cmpX);

    for (auto it = xs.begin(); it != xs.end(); ++it)
        for (auto tt = it->second.begin(); tt != it->second.end(); ++tt)
            adj[tt->orig] += (tt != it->second.begin()) + (tt != --it->second.end());
    for (auto it = ys.begin(); it != ys.end(); ++it)
        for (auto tt = it->second.begin(); tt != it->second.end(); ++tt)
            adj[tt->orig] += (tt != it->second.begin()) + (tt != --it->second.end());

    ords.push_back(Post{0,0,0});
    dfs(1);

    for (int i = 1; i <= p; ++i)
        tot_dis += dis[i + 1] = dist(ords[i], ords[(i) % p + 1]);
    for (int i = 2; i <= p; ++i)
        dis[i] += dis[i - 1];
    
    cout << '\n';
    
    int x1, y1, x2, y2;
    while (n--) {
        cin >> x1 >> y1 >> x2 >> y2;
        pair<Post, Post> ss = nearestPoints(x1, y1);
        pair<Post, Post> es = nearestPoints(x2, y2);
        ll mn = 0x7fffffffffffffff, mn_ind;
        if (debug)cout << ss.first.x << ',' << ss.first.y << ' ' << ss.second.x << ',' << ss.second.y << '\n';
        if (debug)cout << es.first.x << ',' << es.first.y << ' ' << es.second.x << ',' << es.second.y << '\n';
        const ll tmp1 = distPlusSegs(x1, y1, x2, y2, ss.first, es.first);
        const ll tmp2 = distPlusSegs(x1, y1, x2, y2, ss.first, es.second);
        const ll tmp3 = distPlusSegs(x1, y1, x2, y2, ss.second, es.first);
        const ll tmp4 = distPlusSegs(x1, y1, x2, y2, ss.second, es.second);
        if (debug) cout << tmp1 << ' ' << tmp2 << ' ' << tmp3 << ' ' << tmp4 << '\n';
        if (tmp1 < mn) {
            mn = tmp1;
            mn_ind = 1;
        }
        if (tmp2 < mn) {
            mn = tmp2;
            mn_ind = 2;
        }
        if (tmp3 < mn) {
            mn = tmp3;
            mn_ind = 3;
        }
        if (tmp4 < mn) {
            mn = tmp4;
            mn_ind = 4;
        }
        switch (mn_ind) {
        case 1:
            doDiff(x1, y1, x2, y2, ss.first, es.first);
            break;
        case 2:
            doDiff(x1, y1, x2, y2, ss.first, es.second);
            break;
        case 3:
            doDiff(x1, y1, x2, y2, ss.second, es.first);
            break;
        case 4:
            doDiff(x1, y1, x2, y2, ss.second, es.second);
            break;
        }
    }

    for (int i = 2; i <= p; ++i)
        cout << (diff[i] += diff[i - 1]) << '\n';

    #ifndef TEST
    while (true);
    #endif

    return 0;
}