#include<bits/stdc++.h>

using ll = long long;
using namespace std;
#define nl "\n";
const ll mod = 1e9+7;


ll c_hash (const string &s,int B){
ll power = 1;
int n = s.size();
int h = 0;

for(int i = n-1;i >= 0;i--){
    h = (h + (s[i] - 'a')*power)%mod;
    power  = (power*B)%mod;
}

return h%mod;

}

int main(){
        int B =37;

        int n ;cin >> n;

        vector<string>st(n);


        for(auto &x:st) cin >> x;


        vector<ll>arr(n);


        for(int i = 0;i < n;i++){
            arr[i] = c_hash(st[i],B);
        }


        sort(arr.begin(),arr.end());

        int q;cin >> q;

        while(q--){
            string t;cin >> t;

            ll h = c_hash(t,B);

            int l = 0,r = n-1;

            while(l <= r){

                int mid = (l+r)/2;

                if(h == arr[mid])
                {cout << "Found at: " << mid << nl;
                break;}
                else if(arr[mid] > h)
                r = --mid;
            else   l =  ++mid;

            }

            if( l > r) cout << "Not Found" << nl;
            
        }

}