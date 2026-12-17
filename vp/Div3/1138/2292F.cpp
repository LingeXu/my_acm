#include <bits/stdc++.h>
using namespace std;
int t, n, m;
vector< vector<int> > graph;
vector<int> fa;
vector<int> color;
vector<char> ok;
int find(int x) {
    return fa[x] == x ? x : fa[x] = find(fa[x]);
}
void dfs(int u) {
    if(color[u] == 1) {
        ok[find(u / 2)] = 1;
        color[u] = 2;
        return;
    }
    color[u] = 1;
    for(int v : graph[u]) {
        if(color[v] == 2)   continue;
        dfs(v);
    }
    color[u] = 2;
    return;
}
void unite(int x, int y) {
    int rx = find(x), ry = find(y);
    if(rx == ry)    return;        
    fa[ry] = rx;
}
void solve() {
    cin >> n >> m;
    graph.assign(2 * n, vector<int>());
    fa.resize(n);
    color.assign(2 * n, 0);
    ok.assign(n, 0);
    for(int i = 0; i < n; i++)
        fa[i] = i;
    for(int i = 0; i < m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        u--;
        v--;
        w--;
        graph[2 * u + 1 - w].push_back(2 * v + w);
        graph[2 * v + 1 - w].push_back(2 * u + w);
        unite(u, v);
    }
    for(int i = 0; i < 2 * n; i++) 
        if(color[i] == 0)
            dfs(i);
    int ans = 0;
    for(int i = 0; i < n; i++) {
        if(fa[i] != i)  continue;
        if(ok[i] == 1)  ans++;
    }
    cout << ans << '\n';
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}