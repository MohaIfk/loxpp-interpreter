#pragma once
#include "types.hpp"
#include <string>
#include <variant>
#include "TokenType.hpp"

#include "Number.hpp"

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