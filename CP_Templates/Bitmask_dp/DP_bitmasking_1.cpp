#include<bits/stdc++.h>

using namespace std;

int n;
//number of ways to create an n length number
//with all digits (0-9) used at least once
int dp[10005][1<<10];
int f(int pos,int mask){
    if(pos == n) return mask == ((1 << 10)-1);

    if(dp[pos][mask] != -1) return dp[pos][mask];

    int low = 0;
    int res = 0;
    if( pos == 0) low = 1; //for leading zero is banned

    for(int i = low; i < 10;i++){
          res += f(pos+1,mask | (1 << i));
    }

    return dp[pos][mask] = res;
}



int main(){

cin >> n;
memeset(dp,-1,sizeof(dp));
cout << f(0,0);


}