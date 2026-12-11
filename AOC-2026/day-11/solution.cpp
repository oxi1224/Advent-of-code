#include <fstream>
#include <string>

// typedef struct instruction {
//   long long a = -1;
//   long long b = -1;
//   int cmp = -1; // 0 -> >; 1 -> <
//   long long c = -1;
// } inst;

void partOne() {
  std::ifstream file("input.txt");
  std::string line;

  long long acc = 2026;
  while (std::getline(file, line)) {
    line = line.substr(6);
    int op = line.find('+') == std::string::npos ? line.find('-', 1) : line.find('+'); // find('-', 1) skips the first - in case its a negative number
    auto cmp = line.find('>') == std::string::npos ? line.find('<') : line.find('>');

    if (cmp != std::string::npos) {
      long long c = std::stoll(line.substr(line.find_last_of(' ')));
      if (line[cmp] == '>' && acc < c) continue;
      if (line[cmp] == '<' && acc > c) continue;
      line = line.substr(0, line.find('i'));
    }

    long long a = line[0] == 'a' ? acc : std::stoll(line.substr(0, op));
    long long b = line[op + 2] == 'a' ? acc : std::stoll(line.substr(op + 2));

    if (line[op] == '-') acc = a - b;
    else if (line[op] == '+') acc = a + b;
  }

  std::printf("Part one: %lld\n", acc);
}

int main() {
  partOne();
}
