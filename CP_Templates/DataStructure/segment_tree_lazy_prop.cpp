#include <bits/stdc++.h>
using namespace std;

using ll = long long;
#define vi vector<int>
#define vll vector<ll>
#define ss string


//update assignment on range
class Segment_tree {
public:
   vll st, arr,lazy;
    int N;

    void build(int node, int left, int right) {
        if (left == right) {
            st[node] = arr[left];
            return;
        }
        
        int mid = (left + right) / 2;
        build(2 * node , left, mid);
        build(2 * node + 1, mid + 1, right);
        
        st[node] = min(st[2 * node],st[2 * node + 1]);
    }

    int rmq(int left_seek, int right_seek, int node, int left, int right) {
        if (left_seek > right || right_seek < left) //outside the queried range
            return INT_MAX;
        
        if (left_seek <= left && right_seek >= right) //covers the range
            return st[node];

        return min(rmq(left_seek, right_seek, 2 * node , left, (left+right)/2),
        rmq(left_seek, right_seek, 2 * node + 1,(left+right)/2 + 1, right));
    }

    void push(int node){
        st[node*2] += lazy[node];
        lazy[2*node] += lazy[node];
        st[2*node+1] += lazy[node];
        lazy[2*node+1] += lazy[node];
        lazy[node] = 0;

    }
    int range_query(int node,int left,int right,int l, int r){
        if(left  > r || right < l)
        return INT_MAX;

        if(left <= l && r <= right)
        return st[node];

        push(node);
        int mid = (right+left)/2;

        return min(range_query(2*node,left,mid,l,r),range_query(2*node+1,mid+1,right,l,r));
    }
    void segment_update(int node,int left,int right,int l,int r,ll addend){
        if(left >= l && right <= r)
        {
            st[node] += addend;
            lazy[node] += addend;
            return;
        }
        if(left > r || right < l)
        return;
        else{
            push(node);
            int mid = (left+right)/2;

            segment_update(2*node,left,mid,l,r,addend);
            segment_update(2*node+1,mid+1,right,l,r,addend);

            st[node] = min(st[2*node],st[2*node+1]);
        }

    }

    void point_update(int idx,int val,int node,int left,int right){
        if(left  == right) {st[node] = val; return;}
     
        int mid = (left+right)/2;

        if(idx <= mid){
            point_update(idx,val,2*node,left,mid);
        }
        else{
            point_update(idx,val,2*node+1,mid+1,right);
        }

        st[node] = min(st[2*node] , st[2*node+1]);
    }

public:
    Segment_tree(const vll &vec) {
        arr.assign(vec.size()+1,0);
     for(int i = 1; i <= vec.size();i++)
        arr[i] = vec[i];

        N= arr.size();
        st.assign(4 * N, 0);
        lazy.assign(4*N,0);

        if (!vec.empty()) {
            build(1, 1, N);
        }
    }

    int rmq(int left, int right) {

        if(left < 1 || right > N) {
            return INT_MAX;
        }

        return rmq(left, right, 1, 1, N);
    }
    void update(int idx,int value){
        arr[idx] = value;
        point_update(idx,value,1,1,arr.size());

    }

    void update(int l,int r,ll val){
        segment_update(1,1,N,l,r,val);
    }
    // void insert(int val,int idx = 0){
    //     arr.insert(arr.begin()+idx,val);
    //     N++;
    //     build(0,0,N-1);
    // }
    // void Delete(int idx){
    //     if(idx < 0 || idx > N-1 || N == 0) 
    //     {cerr << "Index out of bound" <<"\n";return;}

    //     arr.erase(arr.begin()+idx);
    //     N--;

    //     build(0,0,N-1);

    // }
};
