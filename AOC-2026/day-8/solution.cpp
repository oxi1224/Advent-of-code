#include <algorithm>
#include <fstream>
#include <string>

void partOne() {
  std::ifstream file("input.txt");
  std::string line;

  std::string seed;
  int start;
  int length;
  
  int i = 0;
  while (std::getline(file, line)) {
    if (i == 0) seed = line.substr(line.find(' ') + 1);
    else if (i == 1) start += std::stoi(line.substr(line.find_last_of(' ') + 1));
    else if (i == 2) length = std::stoi(line.substr(line.find_last_of(' ') + 1));
    i++;
  }
  
  i = 0;
  while (seed.size() < (start + length)) {
    std::string ext = seed.substr(i, i+1);
    std::reverse(ext.begin(), ext.end());
    seed += ext;
    i++;
  }

  std::printf("Part one: %s\n", seed.substr(start - 1, length).c_str());
}

void partTwo() {
  std::ifstream file("input.txt");
  std::string line;

  std::string seed;
  long long start = 0;
  int length;
  
  int i = 0;
  while (std::getline(file, line)) {
    if (i == 0) seed = line.substr(line.find(' ') + 1);
    else if (i == 1) start += std::stoll(line.substr(line.find_last_of(' ') + 1));
    else if (i == 2) length = std::stoi(line.substr(line.find_last_of(' ') + 1));
    i++;
  }

  start += 100000000000000LL;
  std::string password;

  for (int j = 0; j < length; j++) {
    long long idx = start + j;
    long long n = 1;

    while (idx > seed.size()) {
      while (seed.size() + n * (n + 1) / 2 < idx) n++;

      long long added = idx - (seed.size() + n * (n - 1) / 2);
      idx = 2 * n - added;
      n = 1;
    }
    password += seed[idx - 1];
  }
  std::printf("Part two: %s\n", password.c_str());
}

int main() {
  partOne();
  partTwo();
}
