#include<bits/stdc++.h>

using namespace std;
using ll = long long;
#define nl "\n"

int n;
vector<int>v;
int dp[20005+5][20005+5];
vector<int>spf;

void s_p_f(){

    for(int i = 2; i <= n;i++){
      if(!spf[i]){
        spf[i] = i;
        for(int j = i*i;j <= n;j+=i)
        spf[j] = i;
      }
    }


}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;

    spf.assign(n+1,0);

    s_p_f();


    for(int i = 2;i <= n;i++) {

      cout << i << ": " << spf[i] << nl;


    }

    
return 0;
}