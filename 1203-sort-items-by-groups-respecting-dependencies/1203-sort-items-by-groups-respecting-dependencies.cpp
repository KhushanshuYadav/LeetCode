
class Solution {
    
    // Performs topological sorting using Kahn's Algorithm.
    // Returns empty vector if a cycle exists.
    vector<int> topoSort(vector<vector<int>>& graph, vector<int>& indegree) {
        
        queue<int> q;
        
        int n = graph.size();
        
        // Push all vertices having indegree 0.
        for(int i = 0; i < n; i++) {
            if(indegree[i] == 0) {
                q.push(i);
            }
        }
        
        vector<int> topo;
        
        while(!q.empty()) {
            
            int node = q.front();
            q.pop();
            
            topo.push_back(node);
            
            for(int adjNode : graph[node]) {
                
                indegree[adjNode]--;
                
                if(indegree[adjNode] == 0) {
                    q.push(adjNode);
                }
            }
        }
        
        // If all vertices are not processed, cycle exists.
        if(topo.size() != n) return {};
        
        return topo;
    }

public:
    vector<int> sortItems(int n, int m, vector<int>& group,
                          vector<vector<int>>& beforeItems) {
        
        // STEP 1: Assign unique groups to ungrouped items.
        
        for(int i = 0; i < n; i++) {
            if(group[i] == -1) {
                group[i] = m++;
            }
        }
        
        int totalGroups = m;
        
        // STEP 2: Create item and group graphs.
        
        vector<vector<int>> itemGraph(n);
        vector<vector<int>> groupGraph(totalGroups);
        
        vector<int> itemIndegree(n, 0);
        vector<int> groupIndegree(totalGroups, 0);
        
        // Used to avoid duplicate edges in group graph.
        vector<unordered_set<int>> groupEdges(totalGroups);
        
        for(int i = 0; i < n; i++) {
            
            for(int prev : beforeItems[i]) {
                
                // Item-level edge: prev -> i
                itemGraph[prev].push_back(i);
                itemIndegree[i]++;
                
                int prevGroup = group[prev];
                int currGroup = group[i];
                
                // Group-level edge only if groups differ.
                if(prevGroup != currGroup) {
                    
                    if(groupEdges[prevGroup].insert(currGroup).second) {
                        
                        groupGraph[prevGroup].push_back(currGroup);
                        groupIndegree[currGroup]++;
                    }
                }
            }
        }
        
        // STEP 3: Topologically sort both graphs.
        
        vector<int> itemTopo = topoSort(itemGraph, itemIndegree);
        
        if(itemTopo.empty()) return {};
        
        vector<int> groupTopo = topoSort(groupGraph, groupIndegree);
        
        if(groupTopo.empty()) return {};
        
        // STEP 4: Collect items according to their groups.
        
        vector<vector<int>> groupItems(totalGroups);
        
        for(int item : itemTopo) {
            groupItems[group[item]].push_back(item);
        }
        
        // STEP 5: Arrange groups according to group topological order.
        
        vector<int> ans;
        
        for(int grp : groupTopo) {
            
            for(int item : groupItems[grp]) {
                ans.push_back(item);
            }
        }
        
        return ans;
    }
};
