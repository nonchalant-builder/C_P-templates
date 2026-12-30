#include<bits/stdc++.h>

using namespace std;

#define __lg log2;
//Think this data structure as a table wehre we break
//an interval into lengths of 2's power.using the for loop
//the 2-D array used here..uses dynamic programming.
//first we take according to the logic of the query
//min,max or gcd of length 2 and then 4,8,16..
//the row indexes powered with 2 gives us ans on which
//interval to choose for dp[i][j] it takes the interval from
//[j,j+2^i/(1<<i)]


int main(){

    vector<int>v{1,4,-1,5,3,6,8};

    int n = v.size();


    int l,r;

    cin >> l >> r;

    int K = log2(7);// floor(lg2(7))

    vector<vector<int>>dp(K+1,vector<int>(7,0));

    for(int i = 0;i < 7;i++){
      dp[0][i] = v[i];  
    }

    for(int i = 1;i <= K;i++){
        for(int j = 0; j+(1 << i) <= 7;j++){
            dp[i][j] = min(dp[i-1][j],dp[i-1][j+(1 << (i-1))]);
        }
    }

    int len = r-l+1;

    int P =  log2(len);//floor(lg2(len))

    cout << min(dp[P][l],dp[P][r-(1 << P)+1]);



}