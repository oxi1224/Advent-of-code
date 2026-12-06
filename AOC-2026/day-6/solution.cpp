#include <algorithm>
#include <fstream>
#include <map>
#include <queue>
#include <set>
#include <string>
#include <utility>
#include <vector>

std::vector<int> bfs(int start, int end, std::map<int, std::vector<int>>& graph) {
  std::queue<int> q;
  std::set<int> visited;
  std::map<int, int> back;

  q.push(start);
  visited.insert(start);

  while (!q.empty()) {
    int cur = q.front();
    q.pop();

    if (cur == end) {
      std::vector<int> path;
      while (cur != start) {
        path.push_back(cur);
        cur = back[cur];
      }
      path.push_back(start);
      std::reverse(path.begin(), path.end());
      return path;
    }

    for (int node : graph[cur]) {
      if (visited.contains(node) || graph[node].size() == 4) continue;

      visited.insert(node);
      back[node] = cur;
      q.push(node);
    }
  }
  return {};
}

std::map<int, std::vector<int>> buildGraph() {
  std::ifstream file("input.txt");
  std::map<int, std::vector<int>> graph;

  std::string line;
  while (std::getline(file, line)) {
    int pos = line.find('-');
    int node = std::stoi(line.substr(0, pos));
    int count = 1;
    std::vector<int> connections;
    
    line += ',';
    int next;
    while ((next = line.find(',', pos + 1)) != std::string::npos) {
      int id = std::stoi(line.substr(pos + 1, next - pos - 1));
      connections.push_back(id);

      if (graph.contains(id)) graph[id].push_back(node);
      else graph[id] = std::vector<int>({ node });
      pos = next;
    }

    if (graph.contains(node)) graph[node].append_range(connections);
    else graph[node] = connections;
  }

  return graph;
}

std::vector<std::vector<int>> fillGrid(std::map<int, std::vector<int>>& graph) {
  std::vector<int> corners;
  for (auto entry : graph) {
    if (entry.second.size() == 2) corners.push_back(entry.first);
  }
  
  std::vector<int> path = bfs(corners[0], corners[1], graph); // Pray they arent opposite
  int size = path.size();
  std::vector<std::vector<int>> grid(size, std::vector<int>(size, 0));
  grid[0] = path;

  std::set<int> placed(path.begin(), path.end());
  for (int y = 1; y < size; y++) {
    for (int x = 0; x < size; x++) {
      int up = grid[y - 1][x];
      int left = x > 0 ? grid[y][x - 1] : -1;

      for (int node : graph[up]) {
        if (placed.contains(node)) continue;
        std::vector<int> cons = graph[left]; 
        if (left != -1 && std::find(cons.begin(), cons.end(), node) == cons.end()) continue;

        grid[y][x] = node;
        placed.insert(node);
        break;
      }
    }
  }
  return grid;
}

std::pair<int, int> transform(std::pair<int, int> p, std::pair<int, int> c, int rot, bool flip) {
  int y = p.first - c.first;
  int x = p.second - c.second;
  if (flip) x = -x;
  for (int i = 0; i < rot; i++) {
    int temp = x;
    x = -y;
    y = temp;
  }
  return { y + c.first, x + c.second };
}

const std::pair<int, int> targets[3] = {{ 30, 47 }, { 59, 29 }, { 35, 56 }};
void partTwo() {
  auto graph = buildGraph();
  auto grid = fillGrid(graph);
  int size = grid.size();

  std::pair<int, int> points[4];
  for (int y = 0; y < size; y++) {
    for (int x = 0; x < size; x++) {
      int node = grid[y][x];
      if (node == 1 || node == 2 || node == 3) points[node - 1] = { y, x };
      if (node == 2026) points[3] = { y, x };
    }
  }
  
  int ofX = 47 - points[0].second;
  int ofY = 30 - points[0].first;
  for (auto& p : points) {
    p.first += ofY;
    p.second += ofX;
  }
  
  bool found = false;
  for (int flip = 0; flip < 2; flip++) {
    for (int rot = 0; rot < 4; rot++) {
      auto p2 = transform(points[1], points[0], rot, (bool)flip);
      auto p3 = transform(points[2], points[0], rot, (bool)flip);
      if (p2 != targets[1] || p3 != targets[2]) continue;
      auto answer = transform(points[3], points[0], rot, (bool)flip);
      std::printf("Part two: (%d,%d)\n", answer.second, answer.first);
      found = true;
      break;
    }
    if (found) break;
  }
}

int main() {
  auto graph = buildGraph();
  auto grid = fillGrid(graph);
  
  int mid = grid.size() / 2;
  printf("Part one: %d\n", grid[mid][mid]);

  partTwo();
}
