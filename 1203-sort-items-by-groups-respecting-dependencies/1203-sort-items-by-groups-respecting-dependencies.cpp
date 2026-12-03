class Solution {
public:

    vector<int> topologicalSort(vector<vector<int>>& adj, vector<int>& indegree) {
        queue<int> q;

        for (int i = 0; i < indegree.size(); i++) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }

        vector<int> result;

        while (!q.empty()) {
            int node = q.front();
            q.pop();

            result.push_back(node);

            for (int next : adj[node]) {
                indegree[next]--;

                if (indegree[next] == 0) {
                    q.push(next);
                }
            }
        }

        if (result.size() == indegree.size())
            return result;

        return {};
    }

    vector<int> sortItems(int n, int m, vector<int>& group,
                          vector<vector<int>>& beforeItems) {

        // Step 1: Assign unique groups to ungrouped items
        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = m++;
            }
        }

        // Step 2: Create adjacency lists
        vector<vector<int>> groupGraph(m);
        vector<vector<int>> itemGraph(n);

        vector<int> groupIndegree(m, 0);
        vector<int> itemIndegree(n, 0);

        // Step 3: Build graphs
        for (int i = 0; i < n; i++) {

            for (int prev : beforeItems[i]) {

                if (group[prev] == group[i]) {

                    // Same group: item dependency
                    itemGraph[prev].push_back(i);
                    itemIndegree[i]++;

                } else {

                    // Different groups: group dependency
                    groupGraph[group[prev]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        // Step 4: Topological sort of groups
        vector<int> sortedGroups =
            topologicalSort(groupGraph, groupIndegree);

        if (sortedGroups.empty())
            return {};

        // Step 5: Topological sort of items
        vector<int> sortedItems =
            topologicalSort(itemGraph, itemIndegree);

        if (sortedItems.empty())
            return {};

        // Step 6: Store items according to their groups
        vector<vector<int>> itemsInGroup(m);

        for (int item : sortedItems) {
            itemsInGroup[group[item]].push_back(item);
        }

        // Step 7: Construct final answer
        vector<int> ans;

        for (int g : sortedGroups) {
            for (int item : itemsInGroup[g]) {
                ans.push_back(item);
            }
        }

        return ans;
    }
};