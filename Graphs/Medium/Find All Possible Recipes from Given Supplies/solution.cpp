class Solution {
public:
    vector<string> findAllRecipes(vector<string>& recipes, vector<vector<string>>& ingredients, vector<string>& supplies) {
        unordered_map<string, vector<string>> adj;
        unordered_map<string, int> indegree;

        for(int i=0; i<recipes.size(); i++) {
            for(auto &ingredients : ingredients[i]) {
                adj[ingredients].push_back(recipes[i]);
                indegree[recipes[i]]++;
            }
         }

        queue<string> q;
        for(auto &supply : supplies) {
            q.push(supply);

        }

        vector<string> ans;

        while(!q.empty()) {
            string curr = q.front();
            q.pop();

            for(auto &recipe : adj[curr]) {
                indegree[recipe]--;

                if(indegree[recipe] == 0) {
                    ans.push_back(recipe);
                    q.push(recipe);
                }
            }
        }

        return ans;
    }
};