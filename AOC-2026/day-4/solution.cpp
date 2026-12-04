#include <cstdio>
#include <fstream>
#include <set>
#include <string>

void partOne() {
  std::ifstream file("input.txt");
  std::string barcode;

  int totalCost = 0;
  while (std::getline(file, barcode)) {
    std::set<char> uniqueChars(barcode.begin(), barcode.end());
    uniqueChars.erase('?');

    if (uniqueChars.size() == 0) {
      totalCost += 1;
      continue;
    }

    for (size_t size = uniqueChars.size(); size < barcode.size() + 1; size++) {
      std::string slice(size, '?');
      bool valid = true;

      for (size_t j = 0; j < barcode.size(); j++) {
        char barcodeChar = barcode[j];
        char sliceChar = slice[j % size];

        if (barcodeChar == '?' || barcodeChar == sliceChar) continue;
        if (sliceChar == '?') {
          slice[j % size] = barcodeChar;
          continue;
        } 
        valid = false;
        break;
      }
      if (valid) {
        totalCost += size;
        break;
      }
    }
  }
  std::printf("Part One: %d\n", totalCost);
}

void partTwo() {
  std::ifstream file("input.txt");
  std::string line;

  std::string barcode;
  int totalCost = 0;
  while (std::getline(file, line)) barcode += line;
  
  for (size_t size = 6; size < barcode.size() + 1; size++) {
    std::string slice(size, '?');
    bool valid = true;

    for (size_t j = 0; j < barcode.size(); j++) {
      char barcodeChar = barcode[j];
      char sliceChar = slice[j % size];

      if (barcodeChar == '?' || barcodeChar == sliceChar) continue;
      if (sliceChar == '?') {
        slice[j % size] = barcodeChar;
        continue;
      } 
      valid = false;
      break;
    }
    if (valid) {
      totalCost += size;
      break;
    }
  }
  std::printf("Part Two: %d\n", totalCost);
}

int main() {
  partOne();
  partTwo();
}
