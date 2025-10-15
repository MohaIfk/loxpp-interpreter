#pragma once
#include "Token.h"


namespace Expr {

// Forward declarations
struct Assign;
struct Binary;
struct Grouping;
struct Literal;
struct Unary;
struct Variable;

struct ExprVisitor {
  virtual Object visitAssign(const Assign& expr) = 0;
  virtual Object visitBinary(const Binary& expr) = 0;
  virtual Object visitGrouping(const Grouping& expr) = 0;
  virtual Object visitLiteral(const Literal& expr) = 0;
  virtual Object visitUnary(const Unary& expr) = 0;
  virtual Object visitVariable(const Variable& expr) = 0;
  virtual ~ExprVisitor() = default;
};

struct Expr {
  virtual ~Expr() = default;

  virtual Object accept(ExprVisitor& visitor) const = 0;
};

struct Assign : Expr {
  Token name;
  std::unique_ptr<Expr> value;

  explicit Assign(Token name, std::unique_ptr<Expr> value) : name(name),  value(std::move(value))  {}

  Object accept(ExprVisitor& visitor) const override {
    return visitor.visitAssign(*this);
  }
};

struct Binary : Expr {
  std::unique_ptr<Expr> left;
  Token _operator;
  std::unique_ptr<Expr> right;

  explicit Binary(std::unique_ptr<Expr> left, Token _operator, std::unique_ptr<Expr> right) : left(std::move(left)),  _operator(_operator),  right(std::move(right))  {}

  Object accept(ExprVisitor& visitor) const override {
    return visitor.visitBinary(*this);
  }
};

struct Grouping : Expr {
  std::unique_ptr<Expr> expression;

  explicit Grouping(std::unique_ptr<Expr> expression) : expression(std::move(expression))  {}

  Object accept(ExprVisitor& visitor) const override {
    return visitor.visitGrouping(*this);
  }
};

struct Literal : Expr {
  Object value;

  explicit Literal(Object value) : value(value)  {}

  Object accept(ExprVisitor& visitor) const override {
    return visitor.visitLiteral(*this);
  }
};

struct Unary : Expr {
  Token _operator;
  std::unique_ptr<Expr> right;

  explicit Unary(Token _operator, std::unique_ptr<Expr> right) : _operator(_operator),  right(std::move(right))  {}

  Object accept(ExprVisitor& visitor) const override {
    return visitor.visitUnary(*this);
  }
};

struct Variable : Expr {
  Token name;

  explicit Variable(Token name) : name(name)  {}

  Object accept(ExprVisitor& visitor) const override {
    return visitor.visitVariable(*this);
  }
};

};
