class Solution {
    vector<int> topoSort(vector<vector<int>> adj) {
        int n = adj.size();
        vector<int> indeg(n);

        for(auto &i: adj) {
            for(auto &it: i) {
                indeg[it]++;
            }
        }

        vector<int> res;
        queue<int>q;

        for(int i = 0; i < n; i++) {
            if(!indeg[i]) q.push(i);
        }

        while(!q.empty()) {
            int node = q.front();
            res.push_back(node);
            q.pop();

            for(auto it: adj[node]) {
                indeg[it]--;
                if(!indeg[it]) q.push(it);
            }
        }
        return res;
    }
public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        // Think of the problem like this:
            // Creating links between groups (if group different)
            // Creating links between individual nodes of each group (if group same)
            // Sorting the external group graph first using topo sort
            // Sorting the internal nodes graph then using the same topo sort
            // Storing the internal nodes in the sorted order in their respective groups in a map
            // Traversing along the sorted external group array and resolving the group with the nodes
            // This is our answer

        
        // First group the nodes, treat -1 groups as separate groups (for which we have initialised the `cnt` variable)
        // Create a map called `gmap` that stores which node belongs to which group
        // This map is necessary as we are grouping nodes with -1 group too
        
        unordered_map<int, int> gmap;
        int cnt = m;
        for(int i = 0; i < n; i++) {
            if(group[i] == -1) gmap[i] = cnt++;
            else gmap[i] = group[i];
        }

        // We are going to have two adjacency lists or graphs
        // One graph is links between groups (`adje` - adjacency external)
        // Second graph is links between individual nodes (`adji` - adjacency internal)
        // We will only link the individual nodes if their groups are same
        // Otherwise we will create a link between their different groups instead :D

        

        int groups = gmap.size();
        vector<vector<int>> adje(cnt), adji(n);

        // Now check the dependency array
        // For dependencies between nodes of different groups:
        //  // Create an edge between the groups
            // That is add an entry in `adje` 

        // For dependencies between nodes of the same group:
            // Create an edge between the nodes 
            // That is add an entry in `adji`

        for(int i = 0; i < n; i++) {
            for(auto it: beforeItems[i]) {
                if(gmap[it] == gmap[i]) {
                    adji[it].push_back(i);
                } else {
                    adje[gmap[it]].push_back(gmap[i]);
                }
            }
        }

        // Now time to sort the external groups graph and the internal groups graph 
        // We know that in topo sort(using kahn) if the nodes come out to be less, that means there was a cycle
        // A cycle betwen groups or inidividual nodes inside a group means no order possible
        // We are hence returning early in those cases

        // Otherwise store the external sorted group sequence in `esort` and internal in `isort`

        vector<int> esort = topoSort(adje);
        if(esort.size() != cnt) return {};

        vector<int> isort = topoSort(adji);
        if(isort.size() != n) return {};

        // We also need a way to resolve the groups into their individual nodes
        // So we map the internal nodes (in their sorted order only using isort) in a map called `imap`

        unordered_map<int, vector<int>> imap;

        for(int i: isort) {
            imap[gmap[i]].push_back(i);
        }

        // Lastly we create a `res` array
        // We traverse on the sorted group sequence and keep resolving the nodes per group
        // We then have our answer in the res array :D

        vector<int> res;
        for(int i = 0; i < cnt; i++) {
            res.insert(res.end(), imap[esort[i]].begin(), imap[esort[i]].end());
        }

        return res;

    }
};