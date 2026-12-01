class Solution {
public:
    int numIslands(vector<vector<char>>& grid) {

        // Number of rows and columns
        int m = grid.size();
        int n = grid[0].size();

        // Total number of islands
        int count = 0;

        // Four directions: Up, Down, Left, Right
        int dr[] = {-1, 1, 0, 0};
        int dc[] = {0, 0, -1, 1};

        // Traverse every cell in the grid
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {

                // Find an unvisited land cell
                if (grid[i][j] == '1') {

                    // Count a new island
                    count++;

                    // Create a queue for BFS
                    queue<pair<int, int>> q;

                    // Insert the starting cell
                    q.push({i, j});

                    // Mark starting cell as visited
                    grid[i][j] = '0';

                    // BFS traversal
                    while (!q.empty()) {

                        // Take row and column from front
                        int r = q.front().first;
                        int c = q.front().second;

                        // Remove the front element
                        q.pop();

                        // Check all four neighbors
                        for (int k = 0; k < 4; k++) {

                            // Calculate neighbor coordinates
                            int nr = r + dr[k];
                            int nc = c + dc[k];

                            // Check boundaries and unvisited land
                            if (nr >= 0 && nr < m &&
                                nc >= 0 && nc < n &&
                                grid[nr][nc] == '1') {

                                // Insert neighbor into queue
                                q.push({nr, nc});

                                // Mark neighbor as visited
                                grid[nr][nc] = '0';
                            }
                        }
                    }
                }
            }
        }

        // Return total number of islands
        return count;
    }
};

        return answer;
    }
};
