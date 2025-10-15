#pragma once
#include "TokenType.hpp"
#include "Token.h"
#include "Expr.hpp"
#include <vector>

using ExprPtr = std::unique_ptr<Expr::Expr>;

namespace Parser {

  class ParseError: std::runtime_error {
  public:
    using _Mybase = std::runtime_error;

    explicit ParseError(const std::string& _Message) : _Mybase(_Message.c_str()) {}

    explicit ParseError(const char* _Message) : _Mybase(_Message) {}
  };

  class Parser {
    std::vector<Token> tokens;
    size_t current = 0;
    bool hadError = false;

    Token peek() const;
    Token previous() const;
    bool isAtEnd() const;
    Token advance();
    bool check(TokenType type) const;
    template<typename... Types> requires (std::is_same_v<Types, TokenType> && ...)
    bool match(Types... types);

    Token consume(TokenType type, const std::string &message);
    public:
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
    ExprPtr parse();

    void synchronize();
  };

  ParseError error(const Token &token, const std::string &message);

};