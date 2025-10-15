#pragma once
#include "TokenType.hpp"
#include "Token.h"
#include "Expr.hpp"
#include "Stmt.hpp"
#include <vector>

using ExprPtr = std::unique_ptr<Expr::Expr>;
using StmtPtr = std::unique_ptr<Stmt::Stmt>;

namespace Parser {

  class ParseError: std::runtime_error {
  public:
    using std::runtime_error::runtime_error;

    ParseError() : std::runtime_error("Parse error") {};
  };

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
    ExprPtr primary();

    StmtPtr printStatement();
    StmtPtr expressionStatement();
    StmtPtr varDeclaration();
    StmtPtr statement();
    StmtPtr declaration();

    std::vector<StmtPtr> parse();

    void synchronize();
  };

  ParseError error(const Token &token, const std::string &message);

};