# Find All Possible Recipes from Given Supplies

| Field | Value |
|-------|-------|
| **Platform** | LeetCode |
| **Difficulty** | Medium |
| **Language** | cpp |
| **Solved On** | December 31, 2026 |
| **Link** | [View Problem](https://leetcode.com/problems/find-all-possible-recipes-from-given-supplies/) |
| **Runtime** | 148 ms |
| **Memory** | 164.6 MB |

## Approach

need to dry run on pan and paper again and again 

## Problem Description

<p>You have information about <code>n</code> different recipes. You are given a string array <code>recipes</code> and a 2D string array <code>ingredients</code>. The <code>i<sup>th</sup></code> recipe has the name <code>recipes[i]</code>, and you can <strong>create</strong> it if you have <strong>all</strong> the needed ingredients from <code>ingredients[i]</code>. A recipe can also be an ingredient for <strong>other </strong>recipes, i.e., <code>ingredients[i]</code> may contain a string that is in <code>recipes</code>.</p>

<p>You are also given a string array <code>supplies</code> containing all the ingredients that you initially have, and you have an infinite supply of all of them.</p>

<p>Return <em>a list of all the recipes that you can create. </em>You may return the answer in <strong>any order</strong>.</p>

<p>Note that two recipes may contain each other in their ingredients.</p>

<p>&nbsp;</p>
<p><span class="float-right -my-0.5 ml-2 inline-flex select-none items-center" data-example-lang-controls=""><span role="group" class="inline-flex h-6 items-center rounded-sd-md bg-sd-muted p-0.5" data-example-lang-toggle=""><button type="button" aria-pressed="true" class="h-5 max-w-[10rem] truncate whitespace-nowrap rounded-sd-sm border px-2 text-xs font-normal leading-none border-sd-border bg-sd-background text-sd-foreground" fdprocessedid="641f3n">Original</button><button type="button" aria-pressed="false" class="h-5 max-w-[10rem] truncate whitespace-nowrap rounded-sd-sm border px-2 text-xs font-normal leading-none border-transparent text-sd-muted-foreground hover:text-sd-foreground" fdprocessedid="ofq41q">C++</button></span></span><strong class="example">Example 1:</strong></p>

<pre><strong>Input:</strong> recipes = ["bread"], ingredients = [["yeast","flour"]], supplies = ["yeast","flour","corn"]
<strong>Output:</strong> ["bread"]
<strong>Explanation:</strong>
We can create "bread" since we have the ingredients "yeast" and "flour".
</pre>

<p><strong class="example">Example 2:</strong></p>

<pre><strong>Input:</strong> recipes = ["bread","sandwich"], ingredients = [["yeast","flour"],["bread","meat"]], supplies = ["yeast","flour","meat"]
<strong>Output:</strong> ["bread","sandwich"]
<strong>Explanation:</strong>
We can create "bread" since we have the ingredients "yeast" and "flour".
We can create "sandwich" since we have the ingredient "meat" and can create the ingredient "bread".
</pre>

<p><strong class="example">Example 3:</strong></p>

<pre><strong>Input:</strong> recipes = ["bread","sandwich","burger"], ingredients = [["yeast","flour"],["bread","meat"],["sandwich","meat","bread"]], supplies = ["yeast","flour","meat"]
<strong>Output:</strong> ["bread","sandwich","burger"]
<strong>Explanation:</strong>
We can create "bread" since we have the ingredients "yeast" and "flour".
We can create "sandwich" since we have the ingredient "meat" and can create the ingredient "bread".
We can create "burger" since we have the ingredient "meat" and can create the ingredients "bread" and "sandwich".
</pre>

<p>&nbsp;</p>
<p><strong>Constraints:</strong></p>

<ul>
	<li><code>n == recipes.length == ingredients.length</code></li>
	<li><code>1 &lt;= n &lt;= 100</code></li>
	<li><code>1 &lt;= ingredients[i].length, supplies.length &lt;= 100</code></li>
	<li><code>1 &lt;= recipes[i].length, ingredients[i][j].length, supplies[k].length &lt;= 10</code></li>
	<li><code>recipes[i], ingredients[i][j]</code>, and <code>supplies[k]</code> consist only of lowercase English letters.</li>
	<li>All the values of <code>recipes</code> and <code>supplies</code>&nbsp;combined are unique.</li>
	<li>Each <code>ingredients[i]</code> does not contain any duplicate values.</li>
</ul>


##  Top Community Optimal Approach

<details>
<summary>Click to expand</summary>

**Title**: C++ | Brute force | Topological sort | Explanation
**Author**: [@shaashaa](https://leetcode.com/shaashaa/)
**Upvotes**: 38 👍
**Link**: [View Original Post](https://leetcode.com/problems/find-all-possible-recipes-from-given-supplies/solutions/1646854/)

---

**Brute force solution**

(1) Insert all the suplies into a hash map.
(2) We use th existing supplies and create the possible recipes. These recipes are also entered into the has map of available items. 
(3) We will keep iterating over all the recipes, and check if that recipe can be created now with new set of ingrdients we have, if yes, we will add it also to the map , else we move to the next recipe. 
(4) We will keep this process running, until we encounter a stage , when we can no longer create new recipes. This is where we break the while loop
(5) We insert all the created recipes into a vector and return the result. 

```
vector<string> findAllRecipes(vector<string>& recipes, vector<vector<string>>& ingredients, vector<string>& supplies) {

	unordered_map<string,bool> available;
	vector<string> res;
	for(auto str:supplies)
		available[str]=true;
	bool keepCooking=true;
	int n=recipes.size();
	vector<int> created(n,0);
	while(keepCooking)
	{
		keepCooking=false;
		for(int i=0;i<n;i++)
		{
			if(created[i])
				continue;
			int count=ingredients[i].size();
			for(auto &s:ingredients[i])
			{
				if(available.find(s)!=available.end())
					count--;
			}
			if(!count)
			{
				keepCooking=true;
				created[i]=1;
				available[recipes[i]]=true;
				res.push_back(recipes[i]);
			}
		}
	}
  return res;
} 
```



**Using Topological sort**

 The dishes which can be cooked with the available supplies will be cooked first.It means recipes have a dependency on ingredients. 
 
 We can contrsuct a directed graph from ingredients to the recipes. 
 The items present in supplies will have zero indegree (zero incoming edges) as those are already cooked and available for use. 
 
 We insert these items in a queue and then one by one pop those elements out, reducing the indegree of the recipe depedent on that item by 1. 
 
 If we encounter a recipe for which indegree has become zero, it means all supplies required for cooking it has been received it has been cooked and can further be used for preparing other recipes. It is also added in the ans vector. 
 

```
 vector<string> findAllRecipes(vector<string> &recipes, vector<vector<string>> &ingredients, vector<string> &supplies)
    {
        // create Directed graph from ingredients to the recipe and store indegree
       map<string, int> indegree;
       map<string, vector<string>> adj;
        for (int i = 0; i < ingredients.size(); i++)
        {
            for (string ing : ingredients[i])
            {
                adj[ing].push_back(recipes[i]);
                indegree[recipes[i]]++;
            }
        }

        queue<string> q;
        vector<string> ans;
    
        for(string item : supplies)
            if(indegree[item] == 0)
                q.push(item);

        while(!q.empty())
        {
            string item = q.front();
            q.pop();
            for(string recipe : adj[item])
            {
                if(--indegree[recipe] == 0)
                {
                    q.push(recipe);
                     ans.push_back(recipe);
                }
            }
        }
        return ans;
    }

```


</details>
