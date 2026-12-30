class Solution {
public:
    int shortestPathBinaryMatrix(vector<vector<int>>& grid) {
        // shortest clear path in the matrix
        // this is something where we need back tracking
        // 1 is rock and 0 is path
        int ROWS = grid.size();
        int COLS = grid[0].size();

        vector<vector<int>> visited (ROWS, vector<int>(COLS,0));
        queue<pair<int, int>> q;

        if(grid[0][0] == 1) {
            return -1;
        }
        q.push({0,0});
        visited[0][0] = 1;
        int len = 1;

        // while the queue isn't empty we will process the coordinates
        while(!q.empty()) {
            // process the coordinates
            int queueSize = q.size();
            vector<vector<int>> temp;
            for(int i = 0; i < queueSize; i++) {
                // process the current front of the matrix
                pair<int,int> current = q.front();
                q.pop();
                int r = current.first;
                int c = current.second;
                // check if this is the end of the matrix
                if(r == ROWS - 1 and c == COLS -1) {
                    return len;
                }

                // get the neighbors
                vector<vector<int>> neighbors{{r+1, c-1},{r+1, c}, {r+1, c+1},{r-1, c-1}, {r-1,c}, {r-1,c+1}, {r, c+1}, {r,c-1}};
                for(int i = 0; i < 8; i++) {
                    int nr = neighbors[i][0];
                    int nc = neighbors[i][1];
                    if(min(nr,nc) < 0 or nr == ROWS or nc == COLS or grid[nr][nc] or visited[nr][nc]) {
                        continue;
                    }
                    temp.push_back({nr,nc});
                }
                // pick the next one
                if(temp.size() > 0) {
                    sort(temp.begin(), temp.end());
                    int nextr = temp[temp.size()-1][0];
                    int nextc = temp[temp.size()-1][1];
                    q.push(pair<int, int>{nextr,nextc});
                    // and mark them as visited
                    visited[nextr][nextc] = 1;
                }
            }
            len++;
        }     
        return -1;   
    }
};