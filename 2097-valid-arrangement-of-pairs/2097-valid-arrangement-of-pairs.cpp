class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {

        unordered_map<int, vector<int>>graph;
        unordered_map<int,int>d;  //node,out-in

        for(auto& p:pairs){

            graph[p[0]].push_back(p[1]);
            d[p[0]]++;
            d[p[1]]--;

        }

        int start=pairs[0][0];

        for(auto& [node,degree]:d){
            if(degree==1){
                start=node;
                break;
            }
        }

        vector<int>path;

        function<void(int)> dfs = [&](int n) {
            auto& e=graph[n];
            while(!e.empty()){
                int adjNode=e.back();
                e.pop_back();
                dfs(adjNode);
            }

            path.push_back(n);
        };

        dfs(start);

        reverse(path.begin(),path.end());

        

        vector<vector<int>>ans;

        for (int i =0; i<(int)path.size()-1; i++) ans.push_back({path[i], path[i + 1]});

        return ans;

        
    }
};