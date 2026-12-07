#include <fstream>
#include <map>
#include <string>
#include <utility>

enum EntryType {
  direct,
  between,
  offset
};

struct entry {
  EntryType type;
  int x = 0;
  int y = 0;
  std::string a = "";
  std::string b = "";
} typedef entry;

std::pair<int, int> getCoords(std::string node, std::map<std::string, entry>& locations) {
  if (!locations.contains(node)) {
    std::printf("%s missing\n", node.c_str());
    return { 0, 0 };
  }

  entry e = locations[node];
  switch (e.type) {
    case EntryType::direct: {
      return { e.x, e.y };
    }
    case EntryType::between: {
      auto [x1, y1] = getCoords(e.a, locations);
      auto [x2, y2] = getCoords(e.b, locations);
      return { (x1 + x2) / 2, (y1 + y2) / 2 };
    }
    case EntryType::offset: {
      auto [oX, oY] = getCoords(e.a, locations);
      return { oX + e.x, oY + e.y };
    }
  }
  return { 0, 0 };
}

void partOne() {
  std::ifstream file("example.txt");
  std::map<std::string, entry> locations;

  std::string line;
  while (std::getline(file, line)) {
    std::string node = line.substr(0, line.find(' '));

    if (line.contains("at")) {
      int i = line.find("at") + 3; // points at first digit of coordinates
      std::string coords = line.substr(i);
      int comma = coords.find(',');
      locations[node] = {
        .type = EntryType::direct,
        .x = std::stoi(coords.substr(0, comma)),
        .y = std::stoi(coords.substr(comma + 1))
      };
    } else if (line.contains("between")) {
      int i = line.find("between") +  8; // points at node A
      std::string part = line.substr(i);
      locations[node] = {
        .type = EntryType::between,
        .a = part.substr(0, part.find(' ')),
        .b = part.substr(part.find_last_of(' ') + 1)
      };
    } else {
      int i = line.find("is") + 3; // points at first character of offset
      std::string part = line.substr(i);
      int comma = part.find(',');
      locations[node] = {
        .type = EntryType::offset,
        .x = std::stoi(part.substr(0, comma)),
        .y = std::stoi(part.substr(comma + 1, part.find(' ') - comma)),
        .a = part.substr(part.find_last_of(' ') + 1)
      };
    }
  }

  auto [x, y] = getCoords("SHOVEL", locations);
  std::printf("Part one: %d,%d\n", x, y);
}

int main() {
  partOne();
}
