#include <algorithm>
#include <cstdio>
#include <fstream>
#include <string>
#include <utility>
#include <vector>

void partOne() {
  std::ifstream file("input.txt");
  std::vector<std::string> grid = {};
  
  std::string line;
  while (std::getline(file, line)) grid.push_back(line);
  
  const int ROWS = grid.size();
  const int COLS = grid[0].size();
  
  int count = 0;
  size_t size = 1;
  while (size < std::min(ROWS, COLS)) {
    for (size_t y = 0; y < ROWS; y++) {
      if (y + size >= ROWS) break;
      for (size_t x = 0; x < COLS; x++) {
        if (x + size >= COLS) break;
        if (
            grid[y][x] != '#' ||
            grid[y+size][x] != '#' ||
            grid[y][x+size] != '#' ||
            grid[y+size][x+size] != '#'
        ) continue;
        count++; 
      }
    }
    size++;
  }
  std::printf("Part One: %d\n", count);
}

void partTwo() {
  std::ifstream file("input.txt");
  
  std::vector<std::string> grid = {};
  std::vector<std::pair<int, int>> trees;

  size_t row = 0;
  std::string line;
  while (std::getline(file, line)) {
    grid.push_back(line);
    for (size_t col = 0; col < line.size(); col++) {
      if (line[col] == '#') trees.push_back(std::make_pair(row, col)) ;
    }
    row++;
  }
  
  const int ROWS = grid.size();
  const int COLS = grid[0].size();

  int count = 0;
  for (size_t i = 0; i < trees.size(); i++) {
    auto treeOne = trees[i];
    for (size_t j = i + 1; j < trees.size(); j++) {
      auto treeTwo = trees[j];
      int dy = treeTwo.first - treeOne.first;
      int dx = treeTwo.second - treeOne.second;
      int sumY = treeTwo.first + treeOne.first;
      int sumX = treeTwo.second + treeOne.second;

      if ((sumY - dx) % 2 != 0 || (sumX + dy) % 2 != 0) continue;

      std::pair<int, int> predictedOne = {
        (sumY - dx) / 2,
        (sumX + dy) / 2
      };
      std::pair<int, int> predictedTwo = {
        (sumY + dx) / 2,
        (sumX - dy) / 2
      };

      if (
        predictedOne.first < 0 || predictedOne.first >= ROWS ||
        predictedTwo.first < 0 || predictedTwo.first >= ROWS ||
        predictedOne.second < 0 || predictedOne.second >= COLS ||
        predictedTwo.second < 0 || predictedTwo.second>= COLS
      ) continue;
      
      if (
        grid[predictedOne.first][predictedOne.second] == '#' &&
        grid[predictedTwo.first][predictedTwo.second] == '#'
      ) count++;
    }
  }
  std::printf("Part Two: %d\n", count / 2);
}

int main() {
  partOne();
  partTwo();
}
