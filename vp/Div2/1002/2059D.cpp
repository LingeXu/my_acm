#include <bits/stdc++.h>
using namespace std;
int t, n, s1, s2, m1, m2;
void solve() {
    cin >> n >> s1 >> s2;
    cin >> m1;
    vector< vector<int> > graph1(n + 1, vector<int>()), graph2(n + 1, vector<int>());
    for(int i = 1; i <= m1; i++) {
        int u, v;
        cin >> u >> v;
        graph1[u].push_back(v);
        graph1[v].push_back(u);
    }
    cin >> m2;
    for(int i = 1; i <= m2; i++) {
        int u, v;
        cin >> u >> v;
        graph2[u].push_back(v);
        graph2[v].push_back(u);
    }
    vector< pair<int, int> > aim;
    for(int i = 1; i <= n; i++) 
        for(int j = 1; j <= n; j++) 
            for(int u : graph1[i]) 
                for(int v : graph2[j]) 
                    if(i == j && u == v) 
                        aim.push_back(make_pair(i, j));
    if(aim.empty()) {
        cout << -1 << '\n';
        return;
    }

    /*for(auto &e : aim)
        cout << e.first << ' ' << e.second << '\n';
    cout << '\n';*/

    vector<vector<int>> dist(n + 1, vector<int>(n + 1, 0x3f3f3f3f));
    auto cmp = [](const pair< int, pair<int, int> > &x, const pair< int, pair<int, int> > &y){
        return x.first > y.first;
    };
    priority_queue< pair< int, pair<int, int> >, vector< pair< int, pair<int, int> > >, decltype(cmp) > pq(cmp); 
    pq.push(make_pair(0, make_pair(s1, s2)));
    dist[s1][s2] = 0;
    while(!pq.empty()) {
        auto x = pq.top();
        pq.pop();
        int u = x.second.first, v = x.second.second;
        if(x.first != dist[u][v])   continue;
        for(int u1 : graph1[u]) {
            for(int v1 : graph2[v]) {
                if(dist[u1][v1] > x.first + abs(u1 - v1)) {
                    dist[u1][v1] = x.first + abs(u1 - v1);
                    pq.push(make_pair(dist[u1][v1], make_pair(u1, v1)));
                }
            }
        }
    }
    int ans = 0x3f3f3f3f;
    for(auto &p : aim)
        ans = min(ans, dist[p.first][p.second]);
    cout << (ans < 0x3f3f3f3f ? ans : -1) << '\n';
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}