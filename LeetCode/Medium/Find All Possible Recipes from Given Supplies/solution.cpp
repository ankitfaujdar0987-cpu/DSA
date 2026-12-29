class Solution {
public:
    vector<string> findAllRecipes(vector<string>& recipes, vector<vector<string>>& ingredients, vector<string>& supplies) {
        unordered_map<string, vector<string>> adj;
        unordered_map<string, int> indegree;

        // Step 1: Build graph and calculate indegree
        for(int i = 0; i < recipes.size(); i++) {

            for(auto &ingredient : ingredients[i]) {

                adj[ingredient].push_back(recipes[i]);

                indegree[recipes[i]]++;
            }
        }

        // Step 2: Push all initially available supplies
        queue<string> q;

        for(auto &supply : supplies) {
            q.push(supply);
        }

        vector<string> ans;

        // Step 3: BFS (Topological Sort)
        while(!q.empty()) {

            string curr = q.front();
            q.pop();

            // Step 4: Find recipes depending on curr
            for(auto &recipe : adj[curr]) {

                indegree[recipe]--;

                // Step 5: All ingredients are available
                if(indegree[recipe] == 0) {

                    ans.push_back(recipe);

                    // This recipe becomes a new supply
                    q.push(recipe);
                }
            }
        }

        return ans;
    }
};