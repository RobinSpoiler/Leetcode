class Solution {
public:
    int ROWS;
    int COLS;

    int shortestPath(vector<vector<int>>& grid) {
        // We are traversing the grid, finding their neighbors, if the neighbors are valid we add them to the queue, after processing a round or layer we add to the length, we stop when we arrive at the last position of the matrix
        // First we compute the number of rows and columns
        ROWS = grid.size();
        COLS = grid[0].size();
        // We will need a visited array
        vector<vector<int>> visited(ROWS, vector<int>(COLS, 0));
        // and a queue that stores coordinates
        queue<pair<int, int>> q;
        // we also initialize the length
        int len = 0;
        // start the queue with the first element of the matrix and mark it as visited
        q.push(pair<int,int>(0,0));
        visited[0][0] = 1;

        // if the first element it's a rock then return -1
        if(grid[0][0]) {
            return -1;
        }
        // now we want to keep processing coordinates as long as the queue is not empty
        while(!q.empty()) {
            // we take our value from the top of the queue
            int qsize = q.size();
            for(int i = 0; i < qsize; i++) {
                pair<int, int> current = q.front();
                // and we remove it from the queue because it's now being processed
                q.pop();
                // we check if the current value is actually the end of the matrix
                int r = current.first;
                int c = current.second;
                if( r == ROWS - 1 and c == COLS -1) {
                    return len;
                }

                // now we want to know the neighbors of the current square
                int neighbors[4][2] = {{r+1, c}, {r-1,c}, {r, c+1}, {r,c-1}};

                for(int j = 0; j < 4; j++) {
                    int neighborRow = neighbors[j][0]; // el neighbors[elpar][elprimervalordelpar]
                    int neighborCol = neighbors[j][1]; // el neighbors[elpar][elsegundovalordelpar]

                    // now we want to verify that the neighbor is actually valid befor inserting it into the queue
                    if(min(neighborRow, neighborCol) < 0 or neighborRow == ROWS or neighborCol == COLS or visited[neighborRow][neighborCol] or grid[neighborRow][neighborCol]) {
                        continue;
                    }
                    q.push(pair<int, int>(neighborRow, neighborCol));
                    visited[neighborRow][neighborCol] = 1;
                }
            }
            // after finalizing a round of the queue it means we've finished a layer, and we need to increase the length
            len++;
        }
        return -1;
    }
};
