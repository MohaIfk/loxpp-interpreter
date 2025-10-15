#pragma once
#include <string>
#include <ostream>
#include <variant>
#include "TokenType.hpp"

#include "Number.hpp"
using Object = std::variant<std::monostate, Number, std::string, bool>;

class Token {
public:
  TokenType type;
  std::string lexeme;
  Object literal;
  unsigned int line;
  unsigned int column;

  Token(TokenType type, const std::string &lexeme, const Object &literal, unsigned int line, unsigned int column);
  ~Token();

  std::string toString() const;
  friend std::ostream& operator<<(std::ostream& os, const Token &t);
};

std::ostream& operator<<(std::ostream& os, const Object &obj);