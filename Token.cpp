#include "Token.h"
#include <iostream>
Token::Token(const TokenType type, const std::string &lexeme, literal_t* literal, const unsigned int line): type(type), lexeme(lexeme), literal(literal), line(line) {}

Token::~Token() {
}

std::ostream& operator<<(std::ostream& os, const Token &t) {
  os << t.type << " " << t.lexeme << " " << t.line;
  return os;
}
