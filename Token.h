#pragma once
#include <string>
#include <ostream>
#include <variant>
#include "TokenType.hpp"

#ifdef NUMBER_USE_INT64_VARIANT
#include "Number.hpp"
using Literal = std::variant<std::monostate, Number, std::string, bool>;
#else // NUMBER_USE_INT64_VARIANT
using Literal = std::variant<std::monostate, double, std::string, bool>;
#endif // NUMBER_USE_INT64_VARIANT

class Token {
  TokenType type;
  std::string lexeme;
  Literal literal;
  unsigned int line;

public:
  Token(TokenType type, const std::string &lexeme, const Literal &literal, unsigned int line);
  ~Token();

  std::string toString() const;
  friend std::ostream& operator<<(std::ostream& os, const Token &t);
};