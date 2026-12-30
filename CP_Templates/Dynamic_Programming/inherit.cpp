#include<bits/stdc++.h>

using namespace std;

long long bin_expo(long long a,long long n){
    long long res = 1;

    while(n){

        if(n&1) res = res*a;

        a = a*a;
        n >>= 1;
    }


    return res;
}


long long sum_of_div(long long n){

    if(n == 2) return ++n;
    
    if(n==1) return 1;

    long long total = 1;

    for(int i =2; 1LL*i*i <= n;i++)
    {
        int e = 1;
        if(n%i == 0){
           while(n%i == 0){
            e++;
            n /= i;
           }
            
           total *= bin_expo(i,e)-1;
           total /=  (i-1);

        }
    }

    if(n > 1){
        total *= (n+1);
    }



return total;
}

int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);

int t;cin >> t;
while(t--)
{long long n;cin >> n ;

cout << sum_of_div(n)-n << "\n";
}

    return 0;
}
