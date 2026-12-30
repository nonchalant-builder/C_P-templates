#include <bits/stdc++.h>
using namespace std;
#define vi vector<int>
 using ll = long long;
 #define  nl "\n"

//in this problem the searching is optimized beacuse we are checking a sub string only once if we 
//are again required to search a substring which was already searched then from the dp array we
//will return the legitimacy and hence "f" function will only give n^2 once 
//after that all the sequence will have O(1) complexity..because we are searching with the largest sequence first
//so commonly it is stored in general

const ll mod = 1e9+7;
int main()
{

    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll r,c,n;
    cin >> r >> c >> n;
    vector<vi>grid(r+1,vi(c+1,0));


    

    for(int i = 0;i<n;i++){
      int x,y;
      cin >> x >> y;

      grid[x][y] = 1;
        }

        vector<vector<ll>>dp(r+1,vector<ll>(c+1,0));


        dp[1][1] = 1;

        for(int i = 2;i<=c;i++){
          dp[1][i] = dp[1][i-1];
          if(grid[1][i]){
              dp[1][i] = 0;
          }
        }
        for(int i = 2;i<=r;i++){
          dp[i][1] = dp[i-1][1];
          if(grid[i][1]){
            dp[i][1] = 0;
          }
        }
        
      
        for(int i =2;i <= r;i++){
          for(int j = 2; j<=c;j++){
            if(grid[i][j]){
              dp[i][j] = 0;
            }
            else{
              dp[i][j] = (dp[i-1][j]%mod + dp[i][j-1]%mod)%mod;
            }
          }
        }

        cout << dp[r][c]%mod << "\n";
    return 0;
}