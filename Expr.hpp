#pragma once
#include "types.hpp"
#include "Token.h"


namespace Expr {

// Forward declarations
struct Assign;
struct Binary;
struct Call;
struct Grouping;
struct Literal;
struct Logical;
struct Unary;
struct Variable;

struct ExprVisitor {
  virtual Object visitAssign(const Assign& expr) = 0;
  virtual Object visitBinary(const Binary& expr) = 0;
  virtual Object visitCall(const Call& expr) = 0;
  virtual Object visitGrouping(const Grouping& expr) = 0;
  virtual Object visitLiteral(const Literal& expr) = 0;
  virtual Object visitLogical(const Logical& expr) = 0;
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

struct Call : Expr {
  std::unique_ptr<Expr> callee;
  Token paren;
  std::unique_ptr<std::vector<std::unique_ptr<Expr>>> arguments;

  explicit Call(std::unique_ptr<Expr> callee, Token paren, std::unique_ptr<std::vector<std::unique_ptr<Expr>>> arguments) : callee(std::move(callee)),  paren(paren),  arguments(std::move(arguments))  {}

  Object accept(ExprVisitor& visitor) const override {
    return visitor.visitCall(*this);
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

struct Logical : Expr {
  std::unique_ptr<Expr> left;
  Token _operator;
  std::unique_ptr<Expr> right;

  explicit Logical(std::unique_ptr<Expr> left, Token _operator, std::unique_ptr<Expr> right) : left(std::move(left)),  _operator(_operator),  right(std::move(right))  {}

  Object accept(ExprVisitor& visitor) const override {
    return visitor.visitLogical(*this);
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
