#include <bits/stdc++.h>
using namespace std;

using ll = long long;
#define vi vector<int>
#define vll vector<ll>
#define ss string

//range update & point query

class BIT {
private:
    vll bit;
    int N; 

    void add(int idx, ll val) {
        for (; idx <= N; idx += idx & (-idx)) {
            bit[idx] += val;
        }
    }

public:
    BIT(int n) {
        N = n + 1;
        bit.assign(N + 1, 0);
    }

    ll point_query(int idx) {
        ll res = 0;
        for (; idx > 0; idx &= ~(idx & -idx)) {
            res += bit[idx];
        }
        return res;
    }

    ll sum(int l,int r){
        return point_query(r) - point_query(l-1);
    }

    void update(int l, int r, ll val) {
        add(l, val);
        add(r + 1, -val);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vll arr(n + 1);
    for (int i = 1; i <= n; i++) {
        cin >> arr[i];
    }

    BIT T(n);

    while (m--) {
        int t;
        cin >> t;

        if (t == 1) {
            int l, r;
            ll val;
            cin >> l >> r >> val;
            T.update(l, r, val);
        } else if(t == 2){
            int idx;
            cin >> idx;
            cout << arr[idx] + T.point_query(idx) << "\n";
        }
        else{
            int l,r;
            cin >> l >> r;

            cout << T.sum(l,r) << "\n";
        }
    }

    return 0;
}