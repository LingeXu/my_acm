#include <bits/stdc++.h>
using namespace std;
string s;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> s;
    int l = 0, r = s.size() - 1;
    vector<int> ans;
    while(l <= r) {
        if(s[l] == s[r]) {
            ans.push_back(l);
            if(l == r)  break;
            ans.push_back(r);
            l++;
            r--;
            continue;
        }
        if(s[l] == s[r - 1]) {
            ans.push_back(l);
            if(l == r - 1)  break;
            ans.push_back(r - 1);
            l++;
            r -= 2;
            continue;
        }
        if(s[l + 1] == s[r]) {
            ans.push_back(l + 1);
            if(l + 1 == r)  break;
            ans.push_back(r);
            l += 2;
            r--;
            continue;
        }
        l++;
        r--;
    }
    sort(ans.begin(), ans.end());
    for(int idx : ans)
        cout << s[idx];
    cout << '\n';
    return 0;
}