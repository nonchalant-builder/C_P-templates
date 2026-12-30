#include <bits/stdc++.h>

using namespace std;

// given an array find the maximum sum of the elements if two consecutive values can not be taken


vector<int> dp(1e5,-1);

int func(vector<int>&v,int N,int n)
{   
    if(N >= n) return 0;

    if(dp[N] != -1) return dp[N];

    int prev = func(v,N+1,n);
    int val2 = func(v,N+2,n)+v[N];



    return dp[N] = max(prev,val2);

}


int solve(vector<int>&v,int N,int n,bool prev){

if(N >= n) return 0;


if(prev == false){
int cal = solve(v,N+1,n,true) + v[N];
int val2 = solve(v,N+1,n,false);

return max(cal,val2);
}
else{
    int val2 = solve(v,N+1,n,false);

return val2;
}

}

int main()
{
    vector<int>v{7,10,7,-2,3};
    int n = v.size();

    cout << solve(v,0,n,false) << endl;
    cout << func(v,0,n);

    return 0;
}