#pragma once
#include "types.hpp"
#include "TokenType.hpp"
#include "Token.h"
#include "Expr.hpp"
#include "Stmt.hpp"
#include <vector>
#include "Errors.hpp"

class Parser {
  std::vector<Token> tokens;
  size_t current = 0;

  Token peek() const;
  Token previous() const;
  bool isAtEnd() const;
  Token advance();
  bool check(TokenType type) const;
  template<typename... Types> requires (std::is_same_v<Types, TokenType> && ...)
  bool match(Types... types);

  Token consume(TokenType type, const std::string &message);
  public:
  bool hadError = false;

  Parser(const std::vector<Token> &tokens);

  ExprPtr expression();
  ExprPtr comma();
  ExprPtr assignment();
  ExprPtr logic_or();
  ExprPtr logic_and();
  ExprPtr equality();
  ExprPtr comparison();
  ExprPtr term();
  ExprPtr factor();
  ExprPtr unary();
  ExprPtr call();
  ExprPtr primary();

  std::unique_ptr<std::vector<std::unique_ptr<Stmt::Stmt>>> block();

  StmtPtr ifStatement();
  StmtPtr printStatement();
  StmtPtr returnStatement();
  StmtPtr whileStatement();
  StmtPtr forStatement();
  StmtPtr expressionStatement();
  std::unique_ptr<Stmt::Function> function(std::string kind, bool is_static);
  StmtPtr varDeclaration();
  StmtPtr classDeclaration();
  StmtPtr statement();
  StmtPtr declaration();

  std::shared_ptr<std::vector<StmtPtr>> parse();

  void synchronize();
};

ParseError error(const Token &token, const std::string &message);