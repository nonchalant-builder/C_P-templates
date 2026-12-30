#include <bits/stdc++.h>
using namespace std;

const int MAX_N = 10;
const int MAX_X = 1005;

string s;
int x;
int dp[1 << MAX_N][MAX_X];

int func(int mask, int mod) {
    int pos = __builtin_popcount(mask);
    if (pos == (int)s.size()) {
        return (mod == 0) ? 1 : 0;
    }

    int &re = dp[mask][mod];
    if (re != -1) return re;

    re = 0;
    for (int i = 0; i < (int)s.size(); i++) {
        if (mask & (1 << i)) continue;
        int next_mod = (1LL * mod * 10 + (s[i] - '0')) % x;
        re += func(mask | (1 << i), next_mod);
    }

    return re;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (!(cin >> t)) return 0;

    while (t--) {
        cin >> s >> x;
        memset(dp, -1, sizeof(dp));
        cout << func(0, 0) << '\n';
    }

    return 0;
}