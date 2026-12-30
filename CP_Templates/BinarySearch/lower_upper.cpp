#include<bits/stdc++.h>

using namespace std;


int U_bound(vector<int>&v,int x){

 int l = 0;
        int r = v.size()-1;


        while(l < r)
        {

            int mid = (l+r)/2;


            if(v[mid] <= x)
            l = mid + 1;
            else 
            r = mid;

        }


        return r;
}


int L_bound(vector<int>&v,int x){
        int l = 0;
        int r = v.size()-1;


        while(l < r)
        {

            int mid = (l+r)/2;


            if(v[mid] < x)
            l = mid + 1;
            else 
            r = mid;

        }


        return r;
}

int main(){


vector<int>v{1,1,1,1,1,1,1,1,1,1,1};


cout << v.size()-L_bound(v,1);


// cout << U_bound(v,7);



return 0;
}