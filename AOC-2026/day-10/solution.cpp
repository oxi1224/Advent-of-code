#include <algorithm>
#include <fstream>
#include <string>
#include <utility>
#include <vector>

const int dirs[4][2] = {{ 0, -1 }, { 1, 0 }, { 0, 1 }, { -1, 0 }};

std::vector<int> dfs(int x, int y, std::vector<std::string>& grid, std::vector<std::vector<bool>>& visited, std::vector<int> path) {
  int rows = grid.size();
  int cols = grid[0].size();
  visited[y][x] = true;
  
  for (int i = 0; i < 4; i++) {
    auto dir = dirs[i];
    int nx = x + dir[0];
    int ny = y + dir[1];
    
    if (nx < 0 || nx >= cols || ny < 0 || ny >= rows) continue;
    if (grid[ny][nx] == '#') continue;
    if (grid[ny][nx] == 'S') {
      path.push_back(i);
      return path;
    }
    if (visited[ny][nx]) continue;

    auto newPath = path;
    newPath.push_back(i);
    auto result = dfs(nx, ny, grid, visited, newPath);
    if (!result.empty()) return result;
  }
  return {};
}

void partOne() {
  std::ifstream file("input.txt");
  std::string line;
  
  std::vector<std::vector<std::string>> regions;
  std::vector<std::string> region;
  while (std::getline(file, line)) {
    if (line.size() != 0) {
      region.push_back(line);
      continue;
    }
    regions.push_back(region);
    region.clear();
  }
  regions.push_back(region);

  long long total = 1;
  for (auto& grid : regions) {
    const int rows = grid.size();
    const int cols = grid[0].size();

    long long instructionCount = 0;
    for (int x = 1; x < cols; x += rows - 1) {
      std::vector<std::vector<bool>> visited(rows, std::vector(cols, false));
      std::vector<int> path = dfs(x, 1, grid, visited, {});
      instructionCount += path.size();
    }
    total *= instructionCount;
  }
  std::printf("Part one: %lld\n", total);
}

int main() {
  partOne();
}
