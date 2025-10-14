#pragma once
#include "Token.h"
#include  <vector>
#include  <string>

class Scanner {
public:
  explicit Scanner(const std::string& source);
  ~Scanner();

  std::vector<Token>& scanTokens();
private:
  void addToken(TokenType tokenType);
  void addToken(TokenType tokenType, Literal literal);

  bool isAtEnd() const;
  void scanToken();
  char advance();
  bool match(char expected);
  char peek(int i = 0) const;

  void string();
  void number();

  std::string source;
  std::vector<Token> tokens;
  bool hadError = false;

  unsigned int startPos = 0;
  unsigned int currentPos = 0;
  unsigned int currentLine = 1;
  unsigned int line = 1;
};