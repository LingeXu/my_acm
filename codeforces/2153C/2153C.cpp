#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, n;
void solve() {
    cin >> n;
    map<int, int> mp;
    for(int i = 0; i < n; i++) {
        int x;
        cin >> x;
        mp[x]++;
    }
    int sum = 0, choose = 0;
    vector<int> rem;
    for(auto &[val, cnt] : mp) {
        sum += val * (cnt - cnt % 2);
        choose += cnt - cnt % 2;
        if(cnt & 1) rem.push_back(val);
    }
    sort(rem.begin(), rem.end());
    if((int)rem.size() == 0) {
        if(choose > 2)  cout << sum << '\n';
        else    cout << 0 << '\n';
        return;
    }
    if((int)rem.size() == 1) {
        if(sum > rem[0]) {
            choose++;   
            sum += rem[0];
        }
        if(choose > 2)  cout << sum << '\n';
        else    cout << 0 << '\n';
        return;
    }
    bool ok = false;
    for(int i = (int)rem.size() - 1; i >= 1; i--) {
        if(rem[i] - rem[i - 1] < sum) {
            choose += 2;
            sum += rem[i - 1] + rem[i];
            ok = true;
            break;
        }
    }
    if(!ok && sum > rem[0]) {
        choose++;
        sum += rem[0];
    }
    if(choose > 2)  cout << sum << '\n';
    else    cout << 0 << '\n';
    return;
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}