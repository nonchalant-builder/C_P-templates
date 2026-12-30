#include<bits/stdc++.h>

using namespace std;



int main(){

    vector<int>a{8,3,4,6,5,2,0,7,9,1};


    int n = a.size();
    vector<int> d(n, 1);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++) {
            if (a[j] < a[i])
                d[i] = max(d[i], d[j] + 1);
        }
    }

    int idx =  0;
    int mx = d[0];

    for(int i = 1;i <n;i++){
        if(d[i] > mx){
            idx = i;
            mx = d[i];
        }
    }

    stack<int>st;

    st.push(a[idx]);

    int cur = idx;

    for(int i = idx-1; i>=0;i--){

        if(abs(d[cur] - d[i]) == 1){
            cur = i;
            st.push(a[cur]);
        }
       
    }

    while(!st.empty()){
        cout << st.top() << " ";
        st.pop();
    }   

    cout << "\n";

   
return 0;
    }







   
