
class Solution {
public:
    vector<int> parent;
    vector<int> size;

    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }

    void unite(int x, int y) {
        int rootX = find(x);
        int rootY = find(y);

        if (rootX == rootY) {
            return;
        }

        if (size[rootX] < size[rootY]) {
            swap(rootX, rootY);
        }

        parent[rootY] = rootX;
        size[rootX] += size[rootY];
    }

    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions,
                                vector<vector<int>>& requests) {
        parent.resize(n);
        size.assign(n, 1);

        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }

        vector<bool> answer;

        for (auto& request : requests) {
            int u = request[0];
            int v = request[1];

            int rootU = find(u);
            int rootV = find(v);

            if (rootU == rootV) {
                answer.push_back(true);
                continue;
            }

            bool valid = true;

            for (auto& restriction : restrictions) {
                int x = find(restriction[0]);
                int y = find(restriction[1]);

                if ((x == rootU && y == rootV) ||
                    (x == rootV && y == rootU)) {
                    valid = false;
                    break;
                }
            }

            if (valid) {
                unite(rootU, rootV);
                answer.push_back(true);
            } else {
                answer.push_back(false);
            }
        }

        return answer;
    }
};
