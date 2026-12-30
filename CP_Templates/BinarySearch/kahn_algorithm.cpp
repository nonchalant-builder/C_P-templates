#include <bits/stdc++.h>

using namespace std;


int main() {
    int numVertices = 6;
    vector<vector<int>> adj(numVertices,vector<int>());

    vector<pair<int, int>> edges = {
        {5, 0}, {5, 2}, {4, 0}, {4, 1}, {2, 3}, {3, 1}
    };

    for (const auto& edge : edges) {
        adj[edge.first].push_back(edge.second);
    }


    vector<int>indegree(6,0);

    for(auto &x:edges){
     indegree[x.second]++;
    }

    queue<int>q;

  for(int i =0;i < 6;i++){
    if(indegree[i] == 0) q.push(i);
  }

    vector<int>ans;

    while(!q.empty()){
        int v = q.front();
        q.pop();

        ans.push_back(v);
        for(auto x:adj[v]){
            indegree[x]--;
            if(indegree[x] == 0){
                q.push(x);
            }
        }
    }

    for(auto x:ans){
        cout << x << " ";
    }

    return 0;
}
