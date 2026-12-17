#include <bits/stdc++.h>
using namespace std;
#define int long long
const int FIG = (1LL << 62);
int t, n, m;
bool ok = true;
vector< vector< pair<int, int> > > graph;
vector<int> dist;
void dfs(int u, int d) {
    dist[u] = d;
    for(auto &[w, v] : graph[u]) {
        if(dist[v] != FIG && dist[v] != dist[u] + w) {
            ok = false;
            break;
        }
        if(dist[v] != FIG && dist[v] == dist[u] + w)
            continue;
        dfs(v, d + w);
    }
    return;
}
void solve() {
    ok = true;
    cin >> n >> m;
    graph.assign(n + 1, vector< pair<int, int> >());
    dist.assign(n + 1, FIG);
    for(int i = 1; i <= m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        graph[u].push_back(make_pair(w, v));
        graph[v].push_back(make_pair(-w, u));
    }
    for(int i = 1; i <= n; i++) {
        if(dist[i] == FIG)
            dfs(i, 0);
        if(!ok) {
            cout << "NO\n";
            return;
        }
    }
    cout << "YES\n";
    return;
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}