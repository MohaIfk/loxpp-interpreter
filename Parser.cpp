#include "Parser.h"
#include "Utils.h"

namespace Parser {
  ParseError error(const Token &token, const std::string &message) {
    Utils::error(token, message);

    return ParseError(message);
  }

  Token Parser::peek() const {
    return tokens[current];
  }

  Token Parser::previous() const {
    return tokens[current - 1];
  }

  bool Parser::isAtEnd() const {
    return peek().type == TokenType::END_OF_FILE;
  }

  Token Parser::advance() {
    if (!isAtEnd()) current++;
    return previous();
  }

  bool Parser::check(TokenType type) const {
    if (isAtEnd()) return false;
    return peek().type == type;
  }

  template<typename... Types> requires (std::is_same_v<Types, TokenType> && ...)
  bool Parser::match(Types... types) {
    return ((check(types) ? (advance(), true) : false) or ...);
  }

  Token Parser::consume(const TokenType type, const std::string &message) {
    if (check(type)) return advance();

    hadError = true;
    throw error(peek(), message);
  }


  Parser::Parser(const std::vector<Token> &tokens) : tokens(tokens) {}

  ExprPtr Parser::expression() {
    return comma();
  }

  ExprPtr Parser::comma() {
    ExprPtr expr = assignment();

    while (match(TokenType::COMMA)) {
      Token op = previous();

      ExprPtr rhs = assignment();
      expr = std::make_unique<Expr::Binary>(std::move(expr), std::move(op), std::move(rhs));
    }

    return expr;
  }

  ExprPtr Parser::assignment() {
    if (match(TokenType::IDENTIFIER)) {
      Token iden = previous();
      if (match(TokenType::EQUAL)) {
        Token op = previous();
        ExprPtr expr = assignment();
        return std::make_unique<Expr::Binary>(std::move(std::make_unique<Expr::Literal>(iden.literal)), std::move(op), std::move(expr));
      }
      throw error(peek(), "Expect EQUAL.");
    }
    return logic_or();
  }

  ExprPtr Parser::logic_or() {
    ExprPtr expr = logic_and();

    while (match(TokenType::OR)) {
      Token op = previous();
      ExprPtr rhs = logic_and();
      expr = std::make_unique<Expr::Binary>(std::move(expr), std::move(op), std::move(rhs));
    }

    return expr;
  }

  ExprPtr Parser::logic_and() {
    ExprPtr expr = equality();

    while (match(TokenType::AND)) {
      Token op = previous();
      ExprPtr rhs = equality();
      expr = std::make_unique<Expr::Binary>(std::move(expr), std::move(op), std::move(rhs));
    }

    return expr;
  }

  ExprPtr Parser::equality() {
    ExprPtr expr = comparison();

    while (match(TokenType::BANG_EQUAL, TokenType::EQUAL_EQUAL)) {
      Token op = previous();
      ExprPtr rhs = comparison();
      expr = std::make_unique<Expr::Binary>(std::move(expr), op, std::move(rhs));
    }

    return expr;
  }

  ExprPtr Parser::comparison() {
    ExprPtr expr = term();

    while (match(TokenType::GREATER, TokenType::GREATER_EQUAL, TokenType::LESS, TokenType::LESS_EQUAL)) {
      Token op = previous();
      ExprPtr rhs = term();
      expr = std::make_unique<Expr::Binary>(std::move(expr), op, std::move(rhs));
    }

    return expr;
  }

  ExprPtr Parser::term() {
    ExprPtr expr = factor();

    while (match(TokenType::MINUS, TokenType::PLUS)) {
      Token op = previous();
      ExprPtr rhs = factor();
      expr = std::make_unique<Expr::Binary>(std::move(expr), op, std::move(rhs));
    }

    return expr;
  }

  ExprPtr Parser::factor() {
    ExprPtr expr = unary();

    while (match(TokenType::SLASH, TokenType::STAR)) {
      Token op = previous();
      ExprPtr rhs = unary();
      expr = std::make_unique<Expr::Binary>(std::move(expr), op, std::move(rhs));
    }

    return expr;
  }

  ExprPtr Parser::unary() {
    if (match(TokenType::BANG, TokenType::MINUS)) {
      Token op = previous();
      ExprPtr rhs = unary();
      return std::make_unique<Expr::Unary>(op, std::move(rhs));
    }

    return primary();
  }

  ExprPtr Parser::primary() {
    if (match(TokenType::FALSE)) return std::make_unique<Expr::Literal>(false);
    if (match(TokenType::TRUE)) return std::make_unique<Expr::Literal>(true);
    if (match(TokenType::NIL)) return std::make_unique<Expr::Literal>(std::monostate{});

    if (match(TokenType::NUMBER, TokenType::STRING)) {
      return std::make_unique<Expr::Literal>(previous().literal);
    }

    if (match(TokenType::LEFT_PAREN)) {
      ExprPtr expr = expression();
      consume(TokenType::RIGHT_PAREN, "Expect ')' after expression.");
      return std::make_unique<Expr::Grouping>(std::move(expr));
    }
    throw error(peek(), "Expect expression.");
  }

  StmtPtr Parser::printStatement() {
    ExprPtr expr = expression();
    consume(TokenType::SEMICOLON, "Expect ';' after value.");
    return std::make_unique<Stmt::Print>(std::move(expr));
  }

  StmtPtr Parser::expressionStatement() {
    ExprPtr expr = expression();
    consume(TokenType::SEMICOLON, "Expect ';' after expression.");
    return std::make_unique<Stmt::Expression>(std::move(expr));
  }

  StmtPtr Parser::statement() {
    if (match(TokenType::PRINT)) return printStatement();

    return expressionStatement();
  }

  std::vector<StmtPtr> Parser::parse() {
    try {
      std::vector<StmtPtr> stmts;
      while (!isAtEnd()) {
        stmts.push_back(statement());
      }
      return stmts;
    } catch (const ParseError& e) {
      return {};
    }
  }

  void Parser::synchronize() {
    advance();

    while (!isAtEnd()) {
      if (previous().type == TokenType::SEMICOLON) return;

      switch (peek().type) {
        case TokenType::CLASS:
        case TokenType::FUN:
        case TokenType::VAR:
        case TokenType::FOR:
        case TokenType::IF:
        case TokenType::WHILE:
        case TokenType::PRINT:
        case TokenType::RETURN:
          return;
        default: advance();
      }
    }
  }

}