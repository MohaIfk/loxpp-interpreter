#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

enum class TokenType
{
  END_OF_FILE = -1,
  LEFT_PAREN = '(',
  RIGHT_PAREN = ')',
  LEFT_BRACE = '{',
  RIGHT_BRACE = '}',
  LEFT_BRACK = '[',
  RIGHT_BRACK = ']',
  COMMA = ',',
  COLON = ':',
  SEMICOLON = ';',
  PLUS = '+',
  MINUS = '-',
  STAR = '*',
  SLASH = '/',
  DOT = '.',
};

constexpr std::string_view toString(const TokenType token) {
  switch (token) {
    case TokenType::LEFT_PAREN: return "LEFT_PAREN";
    case TokenType::RIGHT_PAREN: return "RIGHT_PAREN";
    case TokenType::LEFT_BRACE: return "LEFT_BRACE";
    case TokenType::RIGHT_BRACE: return "RIGHT_BRACE";
    case TokenType::LEFT_BRACK: return "LEFT_BRACK";
    case TokenType::RIGHT_BRACK: return "RIGHT_BRACK";
    case TokenType::COMMA: return "COMMA";
    case TokenType::COLON: return "COLON";
    case TokenType::SEMICOLON: return "SEMICOLON";
    case TokenType::PLUS: return "PLUS";
    case TokenType::MINUS: return "MINUS";
    case TokenType::STAR: return "STAR";
    case TokenType::SLASH: return "SLASH";
    case TokenType::DOT: return "DOT";
    default: return "UNKNOWN";
  }
}

template <typename T>
void add_token(const TokenType tt, T value) {
  std::cout << toString(tt) << " " << static_cast<char>(tt) << " ";
  if constexpr (std::is_pointer_v<T> || std::is_same_v<T, std::nullptr_t>) {
    std::cout << (value == nullptr ? "null" : value);
  } else {
    std::cout << value;
  }
  std::cout << std::endl;
}

void add_token(const TokenType tt) {
  add_token(tt, nullptr);
}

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
    return 1;
  }

  const std::string commode = argv[1];
  if (commode == "tokenize") {
    std::string file_contents = read_file_contents(argv[2]);

    for (char c : file_contents) {
      add_token(static_cast<TokenType>(c));
    }

    std::cout << "EOF  null" << std::endl;
  } else {
    std::cerr << "Usage: ./ltwi tokenize <input_file>" << std::endl;
    return 1;
  }

  return 0;
}