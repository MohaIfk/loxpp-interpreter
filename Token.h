#pragma once
#include <string>
#include <ostream>
#include "TokenType.hpp"

struct literal_t {};

class Token {
  TokenType type;
  std::string lexeme;
  literal_t *literal;
  unsigned int line;

public:
  Token(TokenType type, const std::string &lexeme, literal_t* literal, unsigned int line);
  ~Token();

  friend std::ostream& operator<<(std::ostream& os, const Token &t);
};