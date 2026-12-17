#include <bits/stdc++.h>
using namespace std;
const int INF = 1e9;
int t, n, k;
void solve() {
    cin >> n >> k;
    vector<int> a(n);
    for(int &x : a)
        cin >> x;
    vector<int> b(a.begin(), a.end());
    sort(a.begin(), a.end());
    int inside = (n + k + 1) / 2, x = -INF, y = INF;
    deque<int> dq_mx;
    vector<int> mx(n, -INF);
    for(int i = 0; i < n; i++) {
        while(!dq_mx.empty() && a[dq_mx.back()] <= a[i])  dq_mx.pop_back();
        dq_mx.push_back(i);
        while(!dq_mx.empty() && i - dq_mx.front() >= inside)    dq_mx.pop_front();
        if(i >= inside - 1)
            mx[i] = a[dq_mx.front()];  
    }
    deque<int> dq_mn;
    vector<int> mn(n, INF);
    for(int i = 0; i < n; i++) {
        while(!dq_mn.empty() && a[dq_mn.back()] >= a[i])  dq_mn.pop_back();
        dq_mn.push_back(i);
        while(!dq_mn.empty() && i - dq_mn.front() >= inside)    dq_mn.pop_front();
        if(i >= inside - 1) 
            mn[i] = a[dq_mn.front()];
    }
    for(int i = inside - 1; i < n; i++) {
        if(mx[i] - mn[i] < y - x) {
            x = mn[i];
            y = mx[i];
        }
    }
    cout << x << ' ' << y << '\n';
    for(int i = 0; i < n; i++) {
        if(b[i] < x || b[i] > y)
            a[i] = -1;
        else    a[i] = 1;
    }
    int cur = 0, need = 1, pre = -1;
    for(int i = 0; i < n; i++) {
        if(need == k) {
            cout << pre + 2 << ' ' << n << '\n';
            return;
        }
        cur += a[i];
        if(cur == need) {
            cout << pre + 2 << ' ' << i + 1 << '\n';
            pre = i;
            need++;
        }
    }
    return;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}