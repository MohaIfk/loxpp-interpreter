#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

#include "TokenType.hpp"
#include "Token.h"
#include "Scanner.h"

std::string read_file_contents(const std::string& file_name) {
  std::ifstream file(file_name);
  if (!file.is_open()) {
    std::cerr << "File " << file_name << " not found" << std::endl;
    std::exit(EXIT_FAILURE);
  }

  std::ostringstream buffer;
  buffer << file.rdbuf();
  file.close();
  return buffer.str();
}

int main(const int argc, const char* argv[]) {
  if (argc < 3) {
    std::cerr << "Usage: ./ltwi tokenize <input_file>" << std::endl;
    return 64;
  }

  const std::string commode = argv[1];
  if (commode == "tokenize") {
    const std::string file_contents = read_file_contents(argv[2]);
    Scanner scanner(file_contents);

    for (const std::vector<Token> tokens = scanner.scanTokens(); Token t : tokens) {
      std::cout << t << "\n";
    }

    std::cout << std::endl;
  } else {
    std::cerr << "Usage: ./ltwi tokenize <input_file>" << std::endl;
    return 64;
  }

  return 0;
}