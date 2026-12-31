#include <bits/stdc++.h>

using namespace std;

using ll = long long;

 ll mod = 1e9+7;
const int N_MAX = 2e6;

ll fact[N_MAX+1];
ll inv_fact[N_MAX+1];

ll mulmod(ll a,ll n){
    ll res = 1;
    a %= mod;

    while(n){
        if(n&1)
        res  = res*a%mod;

        a = a*a%mod;

        n >>=1;
    }

    return res;
}

int main() {
   ios::sync_with_stdio(false);
   cin.tie(nullptr);

    fact[0] = 1;

    for(int i = 1;i <= N_MAX;i++){
        fact[i] = (fact[i-1]*i)%mod;
    }

    inv_fact[N_MAX] = mulmod(fact[N_MAX] ,mod-2);

    for(int i = N_MAX - 1; i>= 0;i--){
        inv_fact[i] = inv_fact [i+1] * (i+1) %mod;
    }

  
   ll n,k;

   cin >> n >> k;

   cout << (fact[n]%mod * inv_fact[k]%mod * inv_fact[n-k]%mod)%mod<< "\n";


}