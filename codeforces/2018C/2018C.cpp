#include <bits/stdc++.h>
using namespace std;
int t, n;
vector< vector<int> > graph;
vector<int> depth, mx, deg;
void dfs(int u, int fa) {
    depth[u] = depth[fa] + 1;
    mx[u] = depth[u];
    for(int v : graph[u]) {
        if(v == fa)
            continue;
        dfs(v, u);
        mx[u] = max(mx[u], mx[v]);
    }
    return;
}
void solve() {
    cin >> n;
    graph.assign(n + 1, vector<int>());
    depth.assign(n + 1, 0);
    deg.assign(n + 1, 0);
    mx.assign(n + 1, 1);
    for(int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        graph[u].push_back(v);
        graph[v].push_back(u);
        deg[u]++;
        deg[v]++;
    }
    dfs(1, 0);

    /*for(int i = 1; i <= n; i++)
        cout << "i = " << i << ", mx = " << mx[i] << ", depth = " << depth[i] << '\n';*/
    
    int ans = n - 1;
    vector<int> diff(n + 2, 0);
    for(int i = 1; i <= n; i++) {
        int l = depth[i], r = mx[i];
        diff[l]++;
        diff[r + 1]--;
    }

    /*for(int i = 0; i <= n + 1; i++)
        cout << diff[i] << ' ';
    cout << '\n';*/

    int cur = 0;
    for(int i = 1; i <= n; i++) {
        cur += diff[i];
        ans = min(ans, n - cur);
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