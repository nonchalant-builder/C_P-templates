#include <bits/stdc++.h>
using namespace std;

class Graph
{
    int V;
    vector<vector<int>> adj;

public:

    Graph(int n)
    {
        V = n;
        adj.resize(V);
    }

    // Add an undirected edge.
    void addEdge(int u,int v)
    {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // Remove an undirected edge.
    void removeEdge(int u,int v)
    {
        adj[u].erase(find(adj[u].begin(),adj[u].end(),v));
        adj[v].erase(find(adj[v].begin(),adj[v].end(),u));
    }

    // Standard DFS used to count
    // how many vertices are reachable.
    void dfs(int v, vector<bool>& vis, int &cnt)
    {
        vis[v] = true;
        cnt++;

        for(int x : adj[v])
        {
            if(!vis[x])
                dfs(x, vis, cnt);
        }
    }

    bool isBridge(int u,int v)
    {
        // If this is the only available edge,
        // we must take it.
        if(adj[u].size() == 1)
            return false;

        vector<bool> vis(V,false);

        int cnt1 = 0;

        // Reachable vertices before removing edge.
        dfs(u, vis, cnt1);

        // Temporarily remove edge.
        removeEdge(u,v);

        fill(vis.begin(), vis.end(), false);

        int cnt2 = 0;

        // Reachable vertices after removing edge.
        dfs(u, vis, cnt2);

        // Restore edge.
        addEdge(u,v);

        // If fewer vertices are reachable,
        // removing this edge disconnected the graph.
        return cnt2 < cnt1;
    }

    void fleuryUtil(int u)
    {
        while(!adj[u].empty())
        {
            int next = -1;

            // Search for a non-bridge edge.
            for(int v : adj[u])
            {
                if(!isBridge(u,v))
                {
                    next = v;
                    break;
                }
            }

            // If every edge is a bridge,
            // we are forced to choose one.
            if(next == -1)
                next = adj[u][0];

            // Print current vertex.
            cout << u << " ";

            // Permanently remove chosen edge.
            removeEdge(u,next);

            // Continue from the adjacent vertex.
            u = next;
        }

        // Print the final vertex.
        cout << u << "\n";
    }
};