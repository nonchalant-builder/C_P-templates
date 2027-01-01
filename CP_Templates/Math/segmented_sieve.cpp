#include <bits/stdc++.h>

using namespace std;

using ll = long long;
#define vi vector<int>
#define vll vector<ll>
#define ss string
#define f_incremenet(i,a,b,val) for (int i = a; i <= b; i += val)
#define f_decrement(i,a,b,val) for (int i = a; i >= b; i -= val)

void fillSieve(vector<int>&primes,int N){

    vector<bool>check(N+1,true);
    check[0] = check[1] = false;

    for(int i = 2; i*i <= N;i++)
    {
        if(check[i]){
            for(int j  = i*i;j <= N; j+=i)
                check[j] = false;
        }
    }


   for(int i = 2; i <= N;i++){
    if(check[i]) primes.push_back(i);
   }

}
 
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
   

    vector<int>primes;


    int l,r;

    cin >> l >> r;

    fillSieve(primes,sqrt(r));

    vector<int>answer(r-l+1,1);

    if(l == 1) answer[0] = 0;
    for(auto p:primes){

        int first_multiple = (l/p)*p;

        if(first_multiple < l){
            first_multiple += p;
        }

        for(int j = max(p*p,first_multiple); j<= r;j += p){
            answer[j-l] = 0;
        }

    }

    int cnt = count(answer.begin(),answer.end(),true);

    cout << cnt << "\n";
        for(int i = l; i <= r; i++){
            if(answer[i-l]) cout << i << " ";
        }

}