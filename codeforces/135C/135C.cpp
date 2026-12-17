#include <bits/stdc++.h>
using namespace std;
string s;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> s;
    int n = s.size();
    int cnt0 = 0, cnt1 = 0, cnt2 = 0;
    for(char c : s) {
        if(c == '0')    cnt0++;
        else if(c == '1')   cnt1++;
        else    cnt2++;
    }
    vector<string> ans;
    if(cnt0 <= (n - 2) / 2)
        ans.push_back("11");
    if(cnt1 <= (n - 1) / 2)
        ans.push_back("00");
    if(cnt0 <= n / 2 && cnt1 <= (n + 1) / 2) {
        if(s[n - 1] == '?') {
            if(cnt0 == n / 2)   ans.push_back("01");
            else if (cnt1 == (n + 1) / 2)   ans.push_back("10");
            else {
                ans.push_back("01");
                ans.push_back("10");
            }
        }
        else {
            if(s[n - 1] == '0')
                ans.push_back("10");
            else    ans.push_back("01");
        }
    }
    sort(ans.begin(), ans.end());
    for(string &i : ans)
        cout << i << '\n';
    return 0;
}