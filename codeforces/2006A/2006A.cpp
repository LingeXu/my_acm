#include <bits/stdc++.h>
using namespace std;
int t, n;
string s;
vector< vector<int> > graph;
vector<int> deg;
vector<int> color;
void solve() {
    cin >> n;
    graph.assign(n + 1, vector<int>());
    deg.assign(n + 1, 0);
    color.assign(n + 1, 0);
    for(int i = 1; i <= n - 1; i++) {
        int u, v;
        cin >> u >> v;
        graph[u].push_back(v);
        graph[v].push_back(u);
        deg[u]++;
        deg[v]++;
    }
    cin >> s;
    for(int i = 0; i < n; i++) {
        if(s[i] == '0')
            color[i + 1] = 0;
        else if(s[i] == '1')
            color[i + 1] = 1;
        else    color[i + 1] = -1;
    }
    int emp = 0, leaf = 0;
    for(int i = 1; i <= n; i++) {
        if(i != 1 && deg[i] == 1)   leaf++;
        if(color[i] == -1 && deg[i] != 1 && i != 1)
            emp++;
    }
    if(color[1] != -1) {
        int cnt = 0, ans = 0;
        for(int i = 1; i <= n; i++) {
            if(deg[i] != 1 || i == 1) continue;
            if(color[i] == -1) {
                cnt++;
                continue;
            }
            if(color[i] != color[1])   ans++;
        }
        cout << ans + (cnt + 1) / 2 << '\n';
        return;
    }
    int cnt_0 = 0, cnt_1 = 0, cnt_2 = 0;
    for(int i = 1; i <= n; i++) {
        if(deg[i] != 1 || i == 1) continue;
        if(color[i] == 0)   cnt_0++;
        else if(color[i] == 1)  cnt_1++;
        else    cnt_2++;
    }
    int ans = max(cnt_0, cnt_1) + cnt_2 / 2;
    if(emp % 2 == 0)    cout << ans << '\n';
    else    cout << max(ans, leaf - ans) << '\n';
    return;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}