#include <bits/stdc++.h>
using namespace std;

const int N = 100005;

// Each adjacency list stores:
// (neighbor vertex, unique edge id)
vector<pair<int,int>> adj[N];

// used[id] tells whether an edge has already been traversed.
vector<bool> used;

// Stores the final Euler path/circuit.
vector<int> circuit;

void euler(int start)
{
    // Stack simulates recursive DFS.
    stack<int> st;

    // Start the traversal from the given vertex.
    st.push(start);

    while(!st.empty())
    {
        // Current vertex is always on the top of the stack.
        int v = st.top();

        // Remove already-used edges from the end of the adjacency list.
        // This avoids repeatedly checking the same edges.
        while(!adj[v].empty() && used[adj[v].back().second])
            adj[v].pop_back();

        // If no unused edges remain,
        // then we have completely finished processing this vertex.
        if(adj[v].empty())
        {
            // Add it to the answer.
            // Note:
            // Vertices are added AFTER all outgoing edges are explored,
            // so the result will be in reverse order.
            circuit.push_back(v);

            // Backtrack.
            st.pop();
        }
        else
        {
            // Take one unused edge.
            auto [to, id] = adj[v].back();

            // Remove it from the adjacency list
            // so we never examine it again.
            adj[v].pop_back();

            // Ignore if another copy of this edge
            // was already traversed.
            if(used[id])
                continue;

            // Mark this undirected edge as visited.
            used[id] = true;

            // Continue traversal from the adjacent vertex.
            st.push(to);
        }
    }

    // Because vertices were recorded during backtracking,
    // reverse them to obtain the Euler path.
    reverse(circuit.begin(), circuit.end());
}