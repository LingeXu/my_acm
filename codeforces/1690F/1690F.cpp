#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, n, sz = 0;
string s;
vector< vector<int> > graph(n + 1, vector<int>());
vector<char> vis;
vector<int> rec;
vector<int> ans;
int gcd(int x, int y) {
    if(x == 0)  return y;
    return gcd(y % x, x);
}
int lcm(int x, int y) {
    if(gcd(x, y) == 0)  return 0;
    return x / gcd(x, y) * y;
}
void dfs(int u) {
    sz++;
    vis[u] = 1;
    rec.push_back(u);
    for(int v : graph[u]) {
        if(vis[v] == 1)
            continue;
        dfs(v);
    }
    return;
}
void solve() {
    ans.clear();
    cin >> n >> s;
    graph.assign(n + 1, vector<int>());
    vis.assign(n + 1, 0);
    for(int i = 1; i <= n; i++) {
        int x;
        cin >> x;
        graph[i].push_back(x);
    }
    for(int i = 1; i <= n; i++) {
        if(vis[i] == 1)  continue;
        sz = 0;
        rec.clear();
        dfs(i);
        
        //cout << "sz = " << sz << '\n';

        bool has = false;
        for(int j = 1; j < sz; j++) {
            if(sz % j != 0)
                continue;
            bool ok = true;
            for(int k = 0; k + j < (int)rec.size(); k++) {
                if(s[rec[k] - 1] != s[rec[k + j] - 1]) {
                    ok = false;
                    break; 
                }
            }
            if(ok) {
                ans.push_back(j);
                has = true;
                break;
            }
        }
        if(!has)    ans.push_back(sz);
    }
    int f = 1;
    for(int i : ans) {

        //cout << "i = " << i << '\n';

        f = lcm(f, i);
    }
    cout << f << '\n';
    return;
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}