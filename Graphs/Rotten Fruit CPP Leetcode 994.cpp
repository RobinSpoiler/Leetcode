class Solution {
public:
    int orangesRotting(vector<vector<int>>& grid) {
        // minute is the outer while loop, so every "layer"
        int ROWS = grid.size();
        int COLS = grid[0].size();

        // a queue
        queue<pair<int,int>> q;
        int mins = 0;
        // before we start we need to know where's the first rotten fruit
        bool full = false;
        for(int i = 0; i < ROWS; i++) {
            for(int j = 0;  j < COLS; j++) {
                if(grid[i][j] == 2) {
                    // initialize queue
                    q.push({i,j});
                }else if(grid[i][j] == 1) {
                    full = true;
                }
            }
        }
        if(!full) {
            return 0;
        }
        if(q.empty()) {
            return -1;
        }
        // we don't mark it as visited because 2 is the visited mark

        while(!q.empty()) {
            // get the queue len and let's parse only the values in there so far
            int ql = q.size();
            for(int i = 0; i < ql; i++) {
                // process the first value of the queue
                pair<int,int> current = q.front();
                q.pop();
                
                int r = current.first;
                int c = current.second;

                // r and c are valid we need to find it's neighbors
                int neighbors[4][2] = {{r+1,c}, {r-1,c}, {r,c+1}, {r,c-1}};
                for(int j = 0; j < 4; j++) {
                    int nr = neighbors[j][0];
                    int nc = neighbors[j][1];
                    // if the coordinates are invalid then don't add them to the queue
                    if(min(nr,nc) < 0 or nr == ROWS or nc == COLS or grid[nr][nc] == 2 or grid[nr][nc] == 0) {
                        continue;
                    }
                    if(grid[r][c] == 2) {
                        grid[nr][nc] = 2;
                        q.push({nr,nc});
                    }
                }
            }
            mins++;
        }
        // check is after the queue is empty there are still fruits
        for(int i = 0; i < ROWS; i++) {
            for(int j = 0;  j < COLS; j++) {
                if(grid[i][j] == 1) {
                    q.push({j,j});
                }
            }
        }
        if(q.empty()) {
            // no more fruits, we return the minutes
            return mins-1;
        }
        // still fruits, we return -1
        return -1;
    }
};
