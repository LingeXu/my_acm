#include <bits/stdc++.h>
using namespace std;
#define int long long
int n, d;
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> n >> d;
    vector<int> a(n + 1), b(n + 1), pos1(n + 1), pos2(n + 1), p(n + 1);
    for(int i = 1; i <= n; i++) {
        cin >> a[i];
        pos1[a[i]] = i;
    }
    int turn = 0;
    for(int i = 1; i <= n; i++) {
        cin >> b[i];
        pos2[b[i]] = i;
        p[i] = pos1[b[i]];
        if(i > 1 && pos1[b[i]] < pos1[b[i - 1]])  turn++;
    }
    int ans = p[n] + n * (turn - 1);
    auto addturn = [&](int i) {
        return (i >= 1 && i + 1 <= n && p[i] > p[i + 1]) ? 1 : 0;
    };
    auto swapp = [&](int i, int j) {
        if(i > j)   swap(i, j);
        set<int> s = {i - 1, i, j - 1, j};
        int delta = 0;
        for(int i : s)
            delta -= addturn(i);
        swap(p[i], p[j]);
        for(int i : s)
            delta += addturn(i);
        turn += delta;
        return;
    };
    cout << ans << '\n';
    for(int i = 1; i < d; i++) {
        int c, x, y;
        cin >> c >> x >> y;
        if(c == 1) {
            int u = a[x], v = a[y];
            swapp(pos2[u], pos2[v]);
            swap(a[x], a[y]);
            pos1[u] = y;
            pos1[v] = x;
        }
        else {
            swapp(x, y);
            int u = b[x], v = b[y];
            pos2[u] = y;
            pos2[v] = x;
            swap(b[x], b[y]);
        }
        cout << p[n] + n * (turn - 1) << '\n';
    }
    return 0;
}