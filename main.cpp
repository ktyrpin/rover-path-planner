#include <cstddef>
#include <iostream>
#include <queue>
#include <string>
#include <utility>
#include <vector>

int main() {
    const std::vector<std::string> board = {
        "S#...",
        ".#...",
        "...G.",
        ".....",
        "....."
    };

    for (const std::string& row : board) {
        std::cout << row << std::endl;
    }

    std::size_t startRow = 0;
    std::size_t startCol = 0;
    std::size_t goalRow = 0;
    std::size_t goalCol = 0;

    for (std::size_t row = 0; row < board.size(); ++row) {
        for (std::size_t col = 0; col < board[row].size(); ++col) {
            if (board[row][col] == 'G') {
                goalRow = row;
                goalCol = col;
            } else if (board[row][col] == 'S') {
                startRow = row;
                startCol = col;
            }
        }
    }

    std::queue<std::pair<std::size_t, std::size_t>> toVisit;
    toVisit.push({startRow, startCol});

    std::vector<std::vector<bool>> visited(
        board.size(),
        std::vector<bool>(board[0].size(), false)
    );
    visited[startRow][startCol] = true;

    while (!toVisit.empty()) {
        const auto current = toVisit.front();
        toVisit.pop();

        std::cout << "Checking: (" << current.first << ", "
                  << current.second << ")" << std::endl;

        if (current.first == goalRow && current.second == goalCol) {
            std::cout << "Goal found" << std::endl;
            break;
        }

        // Check the tile below.
        const std::size_t downRow = current.first + 1;
        const std::size_t downCol = current.second;

        if (downRow < board.size() &&
            board[downRow][downCol] != '#' &&
            !visited[downRow][downCol]) {
            visited[downRow][downCol] = true;
            toVisit.push({downRow, downCol});
        }

        // Check the tile above.
        if (current.first > 0) {
            const std::size_t upRow = current.first - 1;
            const std::size_t upCol = current.second;

            if (board[upRow][upCol] != '#' && !visited[upRow][upCol]) {
                visited[upRow][upCol] = true;
                toVisit.push({upRow, upCol});
            }
        }
    }

    std::cout << "Goal: (" << goalRow << ", " << goalCol << ")" << std::endl;
    std::cout << "Start: (" << startRow << ", " << startCol << ")" << std::endl;

    return 0;
}