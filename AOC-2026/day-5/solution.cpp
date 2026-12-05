#include <fstream>
#include <set>
#include <string>
#include <vector>

enum OpType {
  multiply,
  divide,
  append,
  backspace,
  change,
  octal
};

typedef struct Op {
  OpType type;
  int a = 0;
  int b = 0;
} Op;

int execOp(int num, Op op) {
  int res = 0;
  int pos = 1;
  switch (op.type) {
    case OpType::multiply:
      num *= op.a;
      break;
    case OpType::divide:
      num /= op.a;
      break;
    case OpType::append:
      num = num == 0 ? op.a : num * 10 + op.a;
      break;
    case OpType::backspace:
      num /= 10;
      break;
    case OpType::octal:
      while (num > 0) {
        res += (num % 8) * pos;
        pos *= 10;
        num /= 8;
      }
      num = res;
      break;
    case OpType::change:
      do {
        int digit = num % 10;
        res += (digit == op.a ? op.b : digit) * pos;
        pos *= 10;
        num /= 10;
      } while (num > 0);
      num = res;
      break;
  }
  return num;
}

std::vector<Op> parseOperations() {
  std::ifstream file("input.txt");

  std::vector<Op> operations;
  std::string tok;
  while (file >> tok) {
    tok = tok.substr(1, tok.size() - 2);

    if (tok == "oct") {
      operations.push_back({ .type = OpType::octal }) ;
    } else if (tok == "bksp") {
      operations.push_back({ .type = OpType::backspace });
    } else if (tok[0] == '*') {
      operations.push_back({
        .type = OpType::multiply,
        .a = std::stoi(tok.substr(1))
      });
    } else if (tok[0] == '/') {
      operations.push_back({
        .type = OpType::divide,
        .a = std::stoi(tok.substr(1))
      });
    } else if (tok.contains("->")) {
      int pos = tok.find("-");
      operations.push_back({
        .type = OpType::change,
        .a = std::stoi(tok.substr(0, pos)),
        .b = std::stoi(tok.substr(pos + 2))
      });
    } else {
      operations.push_back({
        .type = OpType::append,
        .a = std::stoi(tok)
      });
    }
  }
  return operations;
}

// -------------------

void findResults(int num, std::vector<Op>& operations, int depth, std::set<int>& results) {
  results.insert(num);
  if (depth == 3) return;

  for (auto op : operations) {
    int next = execOp(num, op);
    findResults(next, operations, depth + 1, results);
  }
}

void partOne() {
  std::vector<Op> operations = parseOperations(); 
  std::set<int> results;
  findResults(0, operations, 0, results);
  int total = 0;
  for (int res : results) total += res;
  std::printf("Part One: %d\n", total);
}

// -------------------

void findResults_partTwo(int num, std::vector<Op>& operations, std::set<int>& results) {
  if (num > 9999 || results.contains(num)) return;
  results.insert(num);

  for (auto op : operations) {
    int next = execOp(num, op);
    findResults_partTwo(next, operations, results);
  }
}

void partTwo() {
  std::vector<Op> operations = parseOperations(); 
  std::set<int> results;
  findResults_partTwo(0, operations, results);
  long total = 0;
  for (int res : results) total += res;
  std::printf("Part Two: %li\n", total);
}

int main() {
  partOne();
  partTwo();
}
