#include<bits/stdc++.h>

using namespace std;
using int64 = long long;
#define nl "\n"


int d,x,y;

/*Ax+My = gcd(A,M),(Bezout's Identity).
We can use this equation to find the Multiplicative
Modulo Inverse of A, (i.e A.X ≡ 1(mod M)),iff 
gcd(A,M) = 1. This can be proven from bezout's identity.
The 'x' in bezout's identoty is the Multiplicative Modulo 
Inverse.
It should be [1,M-1]

Use:
--> to calculte (C/A)(mod M) which is (C*A⁻¹)(mod M)
-->If M is Prime, then we can use Fermat's Little Theorem
    A*Aᵖ⁻² ≡ 1(mod M)
*/
void extended_euclude(int A,int M)
{
    if(M == 0){
        d = A;
        x= 1;
        y = 0;
        return;
    }

    extended_euclude(M,A%M);
 int64 temp = x;
    x = y;
    y = temp - (A/M)*y;
}
 int64 binary_expo (int64 a ,int64 n, int64 mod){
 int64 res = 1;
    a %= mod;

    while(n){
        if(n&1) res = res * a %mod;

        a = a*a%mod;

        n >>= 1;
    }

    return res;
}

int32_t main(){
    ios::sync_with_stdio(0);
    cin.tie(0);

 int64 a,mod;
    cin >> a >> mod;
    extended_euclude(a,mod);

    //if mod is prime
    /* 
    We will just do:
    cout << binary_expo(a,mod-2,mod);
    else:
    */
    cout << (x%mod+mod)%mod << "\n";

    return 0;
}
