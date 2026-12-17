#include <bits/stdc++.h>
using namespace std;
int t, sum = 0;
string s;
vector<int> cnt(10), rem(10);
bool deal(int &x) {
    int sum = 0;
    while(x) {
        int dig = x % 10;
        if(++cnt[dig] > rem[dig])   return false;
        sum += dig;
        x /= 10;
    }
    x = sum;
    return true;
}
bool check(int x) {
    int cur = 0, cnt = 0;
    while(x) {
        cur += x;
        if(x < 10)  cnt++;
        if(cnt == 2)    break;
        if(!deal(x))
            return false;
    }
    return ((cur == sum) ? true : false);
}
void solve() {
    cin >> s;
    int n = s.size();
    if(n == 1) {
        cout << s << '\n';
        return;
    }
    sum = 0;
    rem.assign(10, 0);
    for(int i = 0; i < n; i++) {
        int dig = s[i] - '0';
        sum += dig;
        rem[dig]++;
    }
    for(int i = 1; i <= sum; i++) {
        cnt.assign(10, 0);
        if(!check(i))   continue;

        //cout << "i = " << i << '\n';

        for(int j = 1; j < 10; j++)
            for(int k = 0; k < rem[j] - cnt[j]; k++)
                cout << j;
        for(int k = 0; k < rem[0] - cnt[0]; k++)
            cout << 0;
        cnt.assign(10, 0);
        int tmp = i;
        while(tmp) {
            cout << tmp;
            if(tmp < 10)  break;
            deal(tmp);
        }
        cout << '\n';
        return;
    }
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}