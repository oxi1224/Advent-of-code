#include <algorithm>
#include <fstream>
#include <map>
#include <string>
#include <utility>
#include <vector>

int main() {
  std::ifstream input("input.txt");
  std::map<int, int> freq;
  
  std::string line;
  while (std::getline(input, line)) {
    int id = std::stoi(line);
    auto entry = freq.find(id);
    if (entry != freq.end()) {
      entry->second++;
    } else {
      freq.insert(std::make_pair(id, 1));
    }
  }
  
  std::vector<std::pair<int, int>> ordered_ids(freq.begin(), freq.end());
  std::sort(ordered_ids.begin(), ordered_ids.end(), [](std::pair<int, int> a, std::pair<int, int> b){ return a.second > b.second; });
  
  std::printf("Part one\n");
  std::printf("Most common IDs: %d, %d, %d\n", ordered_ids[0].first, ordered_ids[1].first, ordered_ids[2].first);
  std::printf("Result: %d\n", ordered_ids[0].first * ordered_ids[1].first * ordered_ids[2].first);
  
  int i = ordered_ids.size() - 1;
  std::printf("\nPart Two\n");
  std::printf("Least common IDs: %d, %d, %d\n", ordered_ids[i].first, ordered_ids[i - 1].first, ordered_ids[i - 2].first);
  std::printf("Result: %d\n", ordered_ids[i].first * ordered_ids[i - 1].first * ordered_ids[i - 2].first);
}
