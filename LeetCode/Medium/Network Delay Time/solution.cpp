class Solution {
public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        // create a adjacency list 
        vector<vector<pair<int, int>>> adj(n+1);

        for(auto &edge : times) {
            int u = edge[0];
            int v = edge[1];
            int w = edge[2];

            adj[u].push_back({v, w});
        }
        // create distance array
        vector<int> dist(n+1, INT_MAX);
        dist[k] = 0;

        // create min heap
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

        pq.push({0, k});

        // Dijkstra's algorithms

        while(!pq.empty()) {
            auto [d, node] = pq.top();
            pq.pop();

            if(d > dist[node]) {
                continue;
            }
            for(auto[neighbor, weight] : adj[node]) {
                int newDist = d + weight;
                if(newDist < dist[neighbor]) {
                    dist[neighbor] = newDist;

                    pq.push({newDist, neighbor});
                 }
            }
        }

        // find maximum distance
        int ans = 0;
        for(int i = 1; i<=n; i++) {
            if(dist[i] == INT_MAX) {
                return -1;
            }
            ans = max(ans, dist[i]);

        }
        return ans;

    }
};