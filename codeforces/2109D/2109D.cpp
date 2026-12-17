#include <bits/stdc++.h>
using namespace std;
#define int long long
const int INF = LLONG_MAX;
int t, n, m, l;
vector< vector<int> > dist;
vector< vector<int> > graph;
struct node {
    int idx, d, p;
};
void bfs() {
    queue<node> q;
    node x{1, 0, 0};
    q.push(x);
    dist[1][0] = 0;
    while(!q.empty()) {
        auto x = q.front();
        q.pop();
        if(x.d > dist[x.idx][x.p])    continue;
        for(int v : graph[x.idx]) {
            if(dist[v][x.p ^ 1] > dist[x.idx][x.p] + 1) {
                dist[v][x.p ^ 1] = dist[x.idx][x.p] + 1;
                q.push(node{v, dist[v][x.p ^ 1], x.p ^ 1});
            }
        }
    }
}
void solve() {
    cin >> n >> m >> l;
    vector<int> a(l);
    int sum = 0;
    int odd_mn = INF;
    for(int &x : a) {
        cin >> x;
        sum += x;
        if(x & 1)   odd_mn = min(odd_mn, x);
    }
    graph.assign(n + 1, vector<int>());
    dist.assign(n + 1, vector<int>(2, INF));
    for(int i = 1; i <= m; i++) {
        int u, v;
        cin >> u >> v;
        graph[u].push_back(v);
        graph[v].push_back(u);
    }
    bfs();
    for(int i = 0; i < n; i++) {
        int node = i + 1;
        if(dist[node][sum % 2] <= sum) {
            cout << '1';
            continue;
        }
        if(odd_mn != INF && dist[node][1 - sum % 2] <= sum - odd_mn) {
            cout << '1';
            continue;
        }
        cout << '0';
    }
    cout << '\n';
    return;
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}