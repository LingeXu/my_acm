#include <bits/stdc++.h>
using namespace std;
#define int long long
int n;
int ans = 0;
vector< vector<int> > graph;
vector<int> in_deg, pre, order, ter, cnt;
vector<char> circle;
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> n;
    graph.assign(n + 1, vector<int>());
    in_deg.assign(n + 1, 0);
    circle.assign(n + 1, 1);
    pre.assign(n + 1, 0);
    ter.assign(n + 1, 0);
    cnt.assign(n + 1, 0);
    for(int i = 1; i <= n; i++) {
        int x;
        cin >> x;
        graph[i].push_back(x);
        in_deg[x]++;
    }
    queue<int> q;
    for(int i = 1; i <= n; i++)
        if(in_deg[i] == 0)
            q.push(i);
    while(!q.empty()) {
        int x = q.front();
        q.pop();
        order.push_back(x);
        circle[x] = 0;
        for(int v : graph[x])
            if(--in_deg[v] == 0)
                q.push(v);
    }
    for(int i = 1; i <= n; i++) {
        if(circle[i] == 1) {
            pre[graph[i][0]] = i;
            ter[i] = i;
        }
    }
    for(int i = (int)order.size() - 1; i >= 0; i--) {
        int idx = order[i];
        ter[idx] = pre[ter[graph[idx][0]]];
    }
    for(int i = 1; i <= n; i++)
        cnt[ter[i]]++;
    int ans = 0;
    for(int i = 1; i <= n; i++)
        ans += cnt[i] * (cnt[i] - 1) / 2;
    cout << ans;
    return 0;
}