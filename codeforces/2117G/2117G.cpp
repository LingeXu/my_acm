#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll INF = (1LL << 62);
int t, n, m;
struct edge {
    int u, v, w;
};
vector<edge> graph;
vector<int> fa, sz;
vector<ll> mn;
int find(int x) {
    return fa[x] == x ? x : fa[x] = find(fa[x]);
}
void unite(int x, int y, int z) {
    int rx = find(x), ry = find(y);
    if(rx != ry) {
        if(sz[rx] < sz[ry])
            swap(rx, ry);
        fa[ry] = rx;
        sz[rx] += sz[ry];
        mn[rx] = min({mn[rx], mn[ry], (ll)z});
    }
}
void solve() {
    cin >> n >> m;
    graph.clear();
    fa.resize(n + 1);
    iota(fa.begin(), fa.end(), 0);
    mn.assign(n + 1, INF);
    sz.assign(n + 1, 1);
    for(int i = 0; i < m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        graph.push_back(edge{u, v, w});
    }
    auto cmp = [&](edge &x, edge &y) {
        return x.w < y.w;
    };
    sort(graph.begin(), graph.end(), cmp);
    ll ans = INF;
    for(auto &[u, v, w] : graph) {
        unite(u, v, w);
        if(find(1) == find(n))
            ans = min(ans, (ll)w + mn[find(1)]);
    }
    cout << ans << '\n';
    return;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}