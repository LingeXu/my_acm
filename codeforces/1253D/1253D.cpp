#include <bits/stdc++.h>
using namespace std;
int t, n, m, mx = 0;
vector< vector<int> > graph;
vector<char> vis;
void dfs(int u) {
    vis[u] = 1;
    mx = max(mx, u);
    for(int v : graph[u]) {
        if(vis[v] == 1)
            continue;
        dfs(v);
    }
}
void solve() {
    cin >> n >> m;
    graph.assign(n + 1, vector<int>());
    vis.assign(n + 1, 0);
    for(int i = 1; i <= m; i++) {
        int u, v;
        cin >> u >> v;
        graph[u].push_back(v);
        graph[v].push_back(u);
    }
    mx = 0;
    int ans = 0;
    for(int i = 1; i <= n; i++) {
        if(vis[i] == 1)
            continue;
        if(i <= mx)
            ans++;
        dfs(i);
    }
    cout << ans << '\n';
    return;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    solve();
    return 0;
}