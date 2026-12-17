#include <bits/stdc++.h>
using namespace std;
int t, n;
void solve() {
    cin >> n;
    vector< vector<int> > graph(n + 1, vector<int>());
    vector<int> in_deg(n + 1);
    for(int i = 1; i <= n; i++) {
        for(int j = 1; j <= n; j++) {
            char x;
            cin >> x;
            if(x == '1' && i <= j) {
                graph[i].push_back(j);
                in_deg[j]++;
            }
        }
    }

    /*for(int i = 1; i <= n; i++)
        cout << in_deg[i] << ' ';
    cout << '\n';*/

    priority_queue< int, vector<int>, less<int> > pq;
    for(int i = 1; i <= n; i++)
        if(in_deg[i] == 0)
            pq.push(i);
    
    while(!pq.empty()) {
        int x = pq.top();
        pq.pop();
        cout << x << ' ';
        for(int v : graph[x])
            if(--in_deg[v] == 0)
                pq.push(v);
    }
    cout << '\n';
    return;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}