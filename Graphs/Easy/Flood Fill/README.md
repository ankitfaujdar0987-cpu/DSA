# Flood Fill

| Field | Value |
|-------|-------|
| **Platform** | LeetCode |
| **Difficulty** | Easy |
| **Language** | cpp |
| **Solved On** | December 28, 2026 |
| **Link** | [View Problem](https://leetcode.com/problems/flood-fill/) |
| **Runtime** | 1 ms |
| **Memory** | 18.6 MB |

## Problem Description

<p>You are given an image represented by an <code>m x n</code> grid of integers <code>image</code>, where <code>image[i][j]</code> represents the pixel value of the image. You are also given three integers <code>sr</code>, <code>sc</code>, and <code>color</code>. Your task is to perform a <strong>flood fill</strong> on the image starting from the pixel <code>image[sr][sc]</code>.</p>

<p>To perform a <strong>flood fill</strong>:</p>

<ol>
	<li>Begin with the starting pixel and change its color to <code>color</code>.</li>
	<li>Perform the same process for each pixel that is <strong>directly adjacent</strong> (pixels that share a side with the original pixel, either horizontally or vertically) and shares the <strong>same color</strong> as the starting pixel.</li>
	<li>Keep <strong>repeating</strong> this process by checking neighboring pixels of the <em>updated</em> pixels&nbsp;and modifying their color if it matches the original color of the starting pixel.</li>
	<li>The process <strong>stops</strong> when there are <strong>no more</strong> adjacent pixels of the original color to update.</li>
</ol>

<p>Return the <strong>modified</strong> image after performing the flood fill.</p>

<p>&nbsp;</p>
<p><span class="float-right -my-0.5 ml-2 inline-flex select-none items-center" data-example-lang-controls=""><span role="group" class="inline-flex h-6 items-center rounded-sd-md bg-sd-muted p-0.5" data-example-lang-toggle=""><button type="button" aria-pressed="true" class="h-5 max-w-[10rem] truncate whitespace-nowrap rounded-sd-sm border px-2 text-xs font-normal leading-none border-sd-border bg-sd-background text-sd-foreground" fdprocessedid="pq85x8">Original</button><button type="button" aria-pressed="false" class="h-5 max-w-[10rem] truncate whitespace-nowrap rounded-sd-sm border px-2 text-xs font-normal leading-none border-transparent text-sd-muted-foreground hover:text-sd-foreground" fdprocessedid="aiquc">C++</button></span></span><strong class="example">Example 1:</strong></p>

<div class="example-block">
<p><strong>Input:</strong> <span class="example-io">image = [[1,1,1],[1,1,0],[1,0,1]], sr = 1, sc = 1, color = 2</span></p>

<p><strong>Output:</strong> <span class="example-io">[[2,2,2],[2,2,0],[2,0,1]]</span></p>

<p><strong>Explanation:</strong></p>

<p><img alt="" src="https://assets.leetcode.com/uploads/2021/06/01/flood1-grid.jpg" style="width: 613px; height: 253px;"></p>

<p>From the center of the image with position <code>(sr, sc) = (1, 1)</code> (i.e., the red pixel), all pixels connected by a path of the same color as the starting pixel (i.e., the blue pixels) are colored with the new color.</p>

<p>Note the bottom corner is <strong>not</strong> colored 2, because it is not horizontally or vertically connected to the starting pixel.</p>
</div>

<p><strong class="example">Example 2:</strong></p>

<div class="example-block">
<p><strong>Input:</strong> <span class="example-io">image = [[0,0,0],[0,0,0]], sr = 0, sc = 0, color = 0</span></p>

<p><strong>Output:</strong> <span class="example-io">[[0,0,0],[0,0,0]]</span></p>

<p><strong>Explanation:</strong></p>

<p>The starting pixel is already colored with 0, which is the same as the target color. Therefore, no changes are made to the image.</p>
</div>

<p>&nbsp;</p>
<p><strong>Constraints:</strong></p>

<ul>
	<li><code>m == image.length</code></li>
	<li><code>n == image[i].length</code></li>
	<li><code>1 &lt;= m, n &lt;= 50</code></li>
	<li><code>0 &lt;= image[i][j], color &lt; 2<sup>16</sup></code></li>
	<li><code>0 &lt;= sr &lt; m</code></li>
	<li><code>0 &lt;= sc &lt; n</code></li>
</ul>


##  Top Community Optimal Approach

<details>
<summary>Click to expand</summary>

**Title**: Python/JS/Go/C++ sol by DFS [w/ Comment]
**Author**: [@brianchiang_tw](https://leetcode.com/brianchiang_tw/)
**Upvotes**: 22 👍
**Link**: [View Original Post](https://leetcode.com/problems/flood-fill/solutions/626424/)

---

Python/JS/Go/C++ sol by DFS and BFS

---

**Implementation** by DFS:

Python:

```
class Solution:
    def floodFill(self, image: List[List[int]], sr: int, sc: int, newColor: int) -> List[List[int]]:
        
        h, w = len(image), len(image[0])
        
		
        def dfs( r, c, src_color):
            
            if r < 0 or c < 0 or r >= h or c >= w or image[r][c] == newColor or image[r][c] != src_color:
                # Reject for invalid coordination, repeated traversal, or different color
                return
            
            # update color
            image[r][c] = newColor
            
            
            # DFS to 4-connected neighbors
            dfs( r-1, c, src_color )
            dfs( r+1, c, src_color )
            dfs( r, c-1, src_color )
            dfs( r, c+1, src_color )
            
        # ---------------------------------------------------------------------------
        
        dfs(sr, sc, src_color = image[sr][sc] )
        
        return image
```

---

Javascript:

```
var floodFill = function(image, sr, sc, newColor) {
    
    let [h, w] = [image.length, image[0].length];
    
    let dfs = function(r, c, srcColor){
        
        if( (r < 0 ) || ( r >=  h ) || ( c < 0) || ( c >= w) 
                     || ( image[r][c] == newColor )          
                     || ( image[r][c] != srcColor )            ){
        
            // Reject for invalid coordination, repeated traversal, or different color      
            return;
                         
        }
        
        
        // update color
        image[r][c] = newColor;
        
        
        // DFS to 4-connected neighbors
        dfs( r-1, c, srcColor );
        dfs( r+1, c, srcColor );
        dfs( r, c-1, srcColor );
        dfs( r, c+1, srcColor );
        
        return;
    }
    
    dfs(sr, sc, image[sr][sc] );
    
    return image;
    
    
};
```

---

Go:

```
func floodFill(image [][]int, sr int, sc int, newColor int) [][]int {
    
    h := len(image)
    w := len(image[0])
    
    var dfs func( int, int, int)
    
    dfs = func( r, c, srcColor int){

        if( (r < 0 ) || ( r >=  h ) || ( c < 0) || ( c >= w) || 
                     ( image[r][c] == newColor )             ||
                     ( image[r][c] != srcColor )            ){

            // Reject for invalid coordination, repeated traversal, or different color      
            return;
        }


        // update color
        image[r][c] = newColor;


        // DFS to 4-connected neighbors
        dfs( r-1, c, srcColor );
        dfs( r+1, c, srcColor );
        dfs( r, c-1, srcColor );
        dfs( r, c+1, srcColor );

        return;
    }
    
    // =====================
    
    dfs(sr, sc, image[sr][sc] );
    return image
}
```


---

C++

```
class Solution {
public:
    vector<vector<int>> floodFill(vector<vector<int>>& image, int sr, int sc, int newColor) {
        
        const int h = image.size(), w = image[0].size();
        
        std::function<void(int, int, int)> dfs;
        
        dfs = [&](int r, int c, int srcColor) -> void{
          
            if( (r < 0 ) || ( r >=  h ) || ( c < 0) || ( c >= w) 
                         || ( image[r][c] == newColor )          
                         || ( image[r][c] != srcColor )            ){

                // Reject for invalid coordination, repeated traversal, or different color      
                return;
            }


            // update color
            image[r][c] = newColor;


            // DFS to 4-connected neighbors
            dfs( r-1, c, srcColor );
            dfs( r+1, c, srcColor );
            dfs( r, c-1, srcColor );
            dfs( r, c+1, srcColor );

            return;
        };
        // ==================================
        
        dfs( sr, sc, image[sr][sc] );
        
        return image;
        
    }
};
```

---

**Implementation** by BFS:

```
from collections import deque
class Solution:
    def floodFill(self, image: List[List[int]], sr: int, sc: int, newColor: int) -> List[List[int]]:
        
        h, w = len(image), len(image[0])
        
        src_color = image[sr][sc]
        
        traversal_queue = deque( [(sr, sc)] )
        
        while traversal_queue:
            
            cur_r, cur_c = traversal_queue.popleft()
            
            if cur_r < 0 or cur_r >= h or cur_c < 0 or cur_c >= w or image[cur_r][cur_c] == newColor  or image[cur_r][cur_c] != src_color:
                continue
            
            # update color
            image[cur_r][cur_c] = newColor
            
            
            # BFS to 4-connected neighbors
            traversal_queue.append( (cur_r-1, cur_c) )
            traversal_queue.append( (cur_r+1, cur_c) )
            traversal_queue.append( (cur_r, cur_c-1) )
            traversal_queue.append( (cur_r, cur_c+1) )
        
        return image
```

</details>
