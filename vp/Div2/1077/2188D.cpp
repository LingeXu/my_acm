#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, x, y;
vector< pair<int, int> > ans;
void find(int x, int y, int C) {
    int b = -1;
    for(int i = 29; i >= 0; i--) {
        if(((x >> i) & 1) && ((y >> i) & 1)) {
            b = i;
            break;
        }
    }
    if(b == -1) {
        if(C == 0)  ans.push_back(make_pair(x, y));
        else    ans.push_back(make_pair(y, x));
        return;
    }
    int below = 0;
    for(int i = 29; i > b; i--)
        below |= x & (1LL << i);
    for(int i = b - 1; i >= 0; i--) 
        if(!((y >> i) & 1)) 
            below |= (1LL << i);
    int above = 0;
    int c = -1;
    for(int i = b + 1; i <= 30; i++) {
        if(!((x >> i) & 1) && !((y >> i) & 1)) {
            c = i;
            break;
        }
    }
    if(c == -1) {
        if(C == 0)  ans.push_back(make_pair(below, y));
        else    ans.push_back(make_pair(y, below));
        return;
    }
    for(int i = 29; i > c; i--)
        above |= x & (1LL << i);
    above |= (1LL << c);
    if(C == 0) {
        ans.push_back(make_pair(below, y));
        ans.push_back(make_pair(above, y));   
    }
    else {
        ans.push_back(make_pair(y, below));
        ans.push_back(make_pair(y, above));  
    } 
}
void solve() {
    ans.clear();
    cin >> x >> y;
    int type = 0;
    find(x, y, type);
    find(y, x, type ^ 1);
    int tmp = LLONG_MAX;
    int fi_p, fi_q;
    for(auto &[p, q] : ans) {
        if(abs(p - x) + abs(q - y) < tmp) {
            tmp = abs(p - x) + abs(q - y);
            fi_p = p;
            fi_q = q;
        }
    }
    cout << fi_p << ' ' << fi_q << '\n';
    return;
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}
