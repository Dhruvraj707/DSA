class Solution {
    bool dfs(vector<vector<char>>& board, int row, int col, int wordIdx, string& word) {
        int rows = board.size();
        int cols = board[0].size();

        // Out of bounds
        if (row < 0 || row >= rows || col < 0 || col >= cols) {
            return false;
        }

        // Already used
        if (!board[row][col]) {
            return false;
        }

        if (board[row][col] != word[wordIdx]) {
            return false;
        }

        char savedValue = board[row][col];
        board[row][col] = '\0';

        if (wordIdx >= word.size() - 1) {
            return true;
        }

        bool up = dfs(board, row - 1, col, wordIdx + 1, word);
        bool down = dfs(board, row + 1, col, wordIdx + 1, word);
        bool left = dfs(board, row, col - 1, wordIdx + 1, word);
        bool right = dfs(board, row, col + 1, wordIdx + 1, word);

        board[row][col] = savedValue;

        return up || down || left || right;
    }

public:
    bool exist(vector<vector<char>>& board, string word) {
        int rows = board.size();
        int cols = board[0].size();

        for (int i = 0; i < board.size(); ++i) {
            vector<char>& row = board[i];

            for (int j = 0; j < row.size(); ++j) {
                if (dfs(board, i, j, 0, word)) {
                    return true;
                }
            }
        }

        return false;
    }
};