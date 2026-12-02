#include <cstdio>
#include <fstream>
#include <map>
#include <string>

void partOne() {
  std::ifstream input("input.txt");

  std::string data;
  std::getline(input, data);
  const std::string pattern = "roygbv";
  
  int cur = 0;
  int distance = 0;
  for (const char c : data) {
    int next = pattern.find(c);
    if (cur == next) {
      distance += pattern.size();
    } else {
      distance += (next - cur + pattern.size()) % pattern.size();
    }
    cur = next;
  }

  std::printf("Part One: %d\n", distance);
}

void partTwo() {
  std::ifstream input("input.txt");
  std::string data;
  std::getline(input, data);

  const std::string pattern = "roygbv";
  const size_t patternSize = pattern.size();
  std::map<char, int> instructionCount = {
    { 'r', 0 },
    { 'o', 0 },
    { 'y', 0 },
    { 'g', 0 },
    { 'b', 0 },
    { 'v', 0 },
  };

  for (const char c : data) instructionCount.find(c)->second++;
  int distance = 0;
  int cur = 0;

  while (true) {
    auto entry = instructionCount.find(pattern[cur]);
    if (entry->second > 0) {
      distance += patternSize * entry->second;
      entry->second = 0;
    }

    auto nextEntry = instructionCount.find(pattern[(cur + 5) % patternSize]);
    int count = 1;
    while (nextEntry->second == 0 && count < patternSize + 1) {
      nextEntry = instructionCount.find(pattern[(cur + 5 - count) % patternSize]);
      count++;
    }
    if (count == patternSize + 1) break;

    int next = pattern.find(nextEntry->first);
    int diff = (next - cur + patternSize) % 6;
    distance += diff;
    nextEntry->second--;
    cur = next;
  }

  std::printf("Part Two: %d\n", distance);
}

int main() {
  partOne();
  partTwo();
}
