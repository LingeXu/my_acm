#include <bits/stdc++.h>
using namespace std;
int n, m;
int dx[4] = {0, -1, 0, 1};
int dy[4] = {-1, 0, 1, 0};
vector< vector<char> > c;
struct Node {
    int x, y, pre, ti, dist;
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> n >> m;
    c.assign(n + 1, vector<char>(m + 1));
    int sx = -1, sy = -1;
    for(int i = 1; i <= n; i++) {
        for(int j = 1; j <= m; j++) {
            cin >> c[i][j];
            if(c[i][j] == 'S') {
                sx = i;
                sy = j;
            }
        }
    }
    auto id = [](int x, int y, int pre, int ti) {
        return ((x - 1) * m + y) * 16 + pre * 4 + ti;
    };
    vector<char> vis(n * m * 16 + 3 * 4 + 3 + 1, 0);
    queue<Node> q;
    q.push({sx, sy, -1, 0, 0});
    while(!q.empty()) {
        auto node = q.front();
        q.pop();
        if(c[node.x][node.y] == 'T') {
            cout << node.dist << '\n';
            return 0;
        }
        for(int i = 0; i < 4; i++) {
            if(node.ti == 3 && i == node.pre)    continue;
            int nx = node.x + dx[i];
            int ny = node.y + dy[i];
            if(nx < 1 || nx > n || ny < 1 || ny > m)    continue;
            if(c[nx][ny] == '#')    continue;
            int nti;
            if(i == node.pre)   nti = node.ti + 1;
            else    nti = 1;
            if(vis[id(nx, ny, i, nti)])
                continue;
            vis[id(nx, ny, i, nti)] = 1;
            q.push({nx, ny, i, nti, node.dist + 1});
        }
    }
    cout << -1 << '\n';
    return 0;
}