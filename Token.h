#pragma once
#include <string>
#include <ostream>
#include <variant>
#include "TokenType.hpp"

using Literal = std::variant<std::monostate, double, std::string, bool>;

class Token {
  TokenType type;
  std::string lexeme;
  Literal literal;
  unsigned int line;

public:
  Token(TokenType type, const std::string &lexeme, Literal literal, unsigned int line);
  ~Token();

  friend std::ostream& operator<<(std::ostream& os, const Token &t);
};