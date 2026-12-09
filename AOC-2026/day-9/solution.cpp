#include <array>
#include <fstream>
#include <map>
#include <string>
#include <vector>

const std::map<char, std::array<int, 4>> traces = {
//           offset
//         P1      P2
// con   y1  x1  y2  x2
  {'|', {-1,  0,  1,  0}},
  {'-', { 0, -1,  0,  1}},
  {'F', { 0,  1,  1,  0}},
  {'7', { 0, -1,  1,  0}},
  {'L', {-1,  0,  0,  1}},
  {'J', {-1,  0,  0, -1}},
};

const std::map<char, int> printTimes = {
  {'|', 2}, {'-', 3}, {'F', 5}, {'7', 7}, {'L', 11}, {'J', 13},
};

const int dirs[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

bool inBounds(int y, int x, int rows, int cols) {
  return y >= 0 && y < rows && x >= 0 && x < cols;
}

bool connectsTo(char trace, int dy, int dx) {
  const auto off = traces.at(trace);
  return (off[0] == dy && off[1] == dx) || (off[2] == dy && off[3] == dx);
}

bool fits(char trace, int y, int x, std::vector<std::string>& grid) {
  const int rows = grid.size();
  const int cols = grid[0].size();

  for (auto& d : dirs) {
    int dy = d[0], dx = d[1];
    int ny = y + dy, nx = x + dx;

    if (!inBounds(ny, nx, rows, cols)) {
      if (connectsTo(trace, dy, dx)) return false;
      continue;
    }

    char n = grid[ny][nx];
    bool isTrace = n != '.' && n != '#';
    if (
      (connectsTo(trace, dy, dx) && (n == '#' || (isTrace && !connectsTo(n, -dy, -dx)))) || // n not connecting
      (!connectsTo(trace, dy, dx) && isTrace && (isTrace && connectsTo(n, -dy, -dx)))       // trace not connecting to n
    ) return false;
  }
  return true;
}

void partOne() {
  std::ifstream file("example.txt");
  std::vector<std::string> grid;
  std::string line;

  while (std::getline(file, line)) grid.push_back(line);

  const int rows = grid.size();
  const int cols = grid[0].size();

  bool changed = true;
  while (changed) {
    changed = false;
    for (int y = 0; y < rows; y++) {
      for (int x = 0; x < cols; x++) {
        if (grid[y][x] != '.') continue;

        std::vector<char> possible;
        for (const auto& [trace, _] : traces) {
          if (fits(trace, y, x, grid)) possible.push_back(trace);
        }
        if (possible.size() == 1) {
          grid[y][x] = possible[0];
          changed = true;
        }
      }
    }
  }

  long long printTime = 0;
  for (int y = 0; y < rows; y++) {
    for (int x = 0; x < cols; x++) {
      char trace = grid[y][x];
      if (trace == '.' || trace == '#') continue;
      printTime += printTimes.at(trace) * (y + x * 1000LL + 1);
    }
  }
  std::printf("Part one: %lld\n", printTime);
}

int main() {
  partOne();
}
