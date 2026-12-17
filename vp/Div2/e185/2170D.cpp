#include <bits/stdc++.h>
using namespace std;
int t, n, q;
string s;
void solve() {
    cin >> n >> q >> s;
    int score = 0, emp = 0;
    for(int i = 0; i < n; i++) {
        char c = s[i];
        if(c == '?')
            emp++;
        else if(c == 'X')   score += 10;
        else if(c == 'V')   score += 5;
        else if(c == 'I' && (i < n - 1 && s[i + 1] != 'I'))    score--;
        else    score++;
    }
    int rem = 0, buf = 0;
    for(int i = 0; i < n;) {
        if(s[i] != '?') {
            i++;
            continue;
        }
        int j = i;
        while(j < n && s[j] == '?')
            j++;
        int l = j - i;
        if((i > 0 && s[i - 1] == 'I') && (j == n || s[j] == 'I')) { 
            rem += (l - 1) / 2;
            buf += ((l % 2 == 0) ? 1 : 0);
        }
        else if((i == 0 || s[i - 1] != 'I') && (j < n && s[j] != 'I')) {
            rem += (l + 1) / 2;
            buf += ((l % 2 == 0) ? 1 : 0);
        }
        else {
            rem += l / 2;
            buf += ((l % 2 == 0) ? 0 : 1);
        }
        i = j;
    }
    while(q--) {
        int cx, cv, ci;
        cin >> cx >> cv >> ci;
        int cnti = max(0, min(emp, ci));
        int cntv = max(0, min(emp - cnti, cv));
        int cntx = max(0, min(emp - cnti - cntv, cx));

        /*cout << "cnti = " << cnti << '\n';
        cout << "cntv = " << cntv << '\n';
        cout << "cntx = " << cntx << '\n';*/

        int nscore = score - cnti + cntv * 5 + cntx * 10;
        if(cnti <= rem) {
            cout << nscore << '\n';
            continue;
        }
        int diff = cnti - rem;
        if(diff <= buf) {
            cout << nscore + 2 * diff << '\n';
            continue;
        }
        cout << nscore + 2 * buf + 4 * (diff - buf) << '\n';
        continue;
    }
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}