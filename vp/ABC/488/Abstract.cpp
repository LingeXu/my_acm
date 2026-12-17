#include <bits/stdc++.h>
using namespace std;
int main() {
    string s, ans;
    cin >> s;
    vector<int> cnt(26);
    for(char c : s) {
        if(cnt[c - 'a'] == 1)   continue;
        cnt[c - 'a']++;
        ans += c;
    }
    cout << ans;
    return 0;
}