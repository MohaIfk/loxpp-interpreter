#pragma once
#include "types.hpp"
#include "Token.h"


namespace Expr {

// Forward declarations
struct Assign;
struct Binary;
struct Call;
struct Get;
struct Grouping;
struct Literal;
struct Logical;
struct Set;
struct Super;
struct This;
struct Unary;
struct Variable;

struct ExprVisitor {
  virtual ObjPtr visitAssign(const Assign& expr) = 0;
  virtual ObjPtr visitBinary(const Binary& expr) = 0;
  virtual ObjPtr visitCall(const Call& expr) = 0;
  virtual ObjPtr visitGet(const Get& expr) = 0;
  virtual ObjPtr visitGrouping(const Grouping& expr) = 0;
  virtual ObjPtr visitLiteral(const Literal& expr) = 0;
  virtual ObjPtr visitLogical(const Logical& expr) = 0;
  virtual ObjPtr visitSet(const Set& expr) = 0;
  virtual ObjPtr visitSuper(const Super& expr) = 0;
  virtual ObjPtr visitThis(const This& expr) = 0;
  virtual ObjPtr visitUnary(const Unary& expr) = 0;
  virtual ObjPtr visitVariable(const Variable& expr) = 0;
  virtual ~ExprVisitor() = default;
};

struct Expr {
  virtual ~Expr() = default;

  virtual ObjPtr accept(ExprVisitor& visitor) const = 0;
};

struct Assign : Expr {
  Token name;
  std::unique_ptr<Expr> value;

  explicit Assign(Token name, std::unique_ptr<Expr> value) : name(name),  value(std::move(value))  {}

  ObjPtr accept(ExprVisitor& visitor) const override {
    return visitor.visitAssign(*this);
  }
};

struct Binary : Expr {
  std::unique_ptr<Expr> left;
  Token _operator;
  std::unique_ptr<Expr> right;

  explicit Binary(std::unique_ptr<Expr> left, Token _operator, std::unique_ptr<Expr> right) : left(std::move(left)),  _operator(_operator),  right(std::move(right))  {}

  ObjPtr accept(ExprVisitor& visitor) const override {
    return visitor.visitBinary(*this);
  }
};

struct Call : Expr {
  std::unique_ptr<Expr> callee;
  Token paren;
  std::unique_ptr<std::vector<std::unique_ptr<Expr>>> arguments;

  explicit Call(std::unique_ptr<Expr> callee, Token paren, std::unique_ptr<std::vector<std::unique_ptr<Expr>>> arguments) : callee(std::move(callee)),  paren(paren),  arguments(std::move(arguments))  {}

  ObjPtr accept(ExprVisitor& visitor) const override {
    return visitor.visitCall(*this);
  }
};

struct Get : Expr {
  std::unique_ptr<Expr> object;
  Token name;

  explicit Get(std::unique_ptr<Expr> object, Token name) : object(std::move(object)),  name(name)  {}

  ObjPtr accept(ExprVisitor& visitor) const override {
    return visitor.visitGet(*this);
  }
};

struct Grouping : Expr {
  std::unique_ptr<Expr> expression;

  explicit Grouping(std::unique_ptr<Expr> expression) : expression(std::move(expression))  {}

  ObjPtr accept(ExprVisitor& visitor) const override {
    return visitor.visitGrouping(*this);
  }
};

struct Literal : Expr {
  ObjPtr value;

  explicit Literal(ObjPtr value) : value(value)  {}

  ObjPtr accept(ExprVisitor& visitor) const override {
    return visitor.visitLiteral(*this);
  }
};

struct Logical : Expr {
  std::unique_ptr<Expr> left;
  Token _operator;
  std::unique_ptr<Expr> right;

  explicit Logical(std::unique_ptr<Expr> left, Token _operator, std::unique_ptr<Expr> right) : left(std::move(left)),  _operator(_operator),  right(std::move(right))  {}

  ObjPtr accept(ExprVisitor& visitor) const override {
    return visitor.visitLogical(*this);
  }
};

struct Set : Expr {
  std::unique_ptr<Expr> object;
  Token name;
  std::unique_ptr<Expr> value;

  explicit Set(std::unique_ptr<Expr> object, Token name, std::unique_ptr<Expr> value) : object(std::move(object)),  name(name),  value(std::move(value))  {}

  ObjPtr accept(ExprVisitor& visitor) const override {
    return visitor.visitSet(*this);
  }
};

struct Super : Expr {
  Token keyword;
  Token method;

  explicit Super(Token keyword, Token method) : keyword(keyword),  method(method)  {}

  ObjPtr accept(ExprVisitor& visitor) const override {
    return visitor.visitSuper(*this);
  }
};

struct This : Expr {
  Token keyword;

  explicit This(Token keyword) : keyword(keyword)  {}

  ObjPtr accept(ExprVisitor& visitor) const override {
    return visitor.visitThis(*this);
  }
};

struct Unary : Expr {
  Token _operator;
  std::unique_ptr<Expr> right;

  explicit Unary(Token _operator, std::unique_ptr<Expr> right) : _operator(_operator),  right(std::move(right))  {}

  ObjPtr accept(ExprVisitor& visitor) const override {
    return visitor.visitUnary(*this);
  }
};

struct Variable : Expr {
  Token name;

  explicit Variable(Token name) : name(name)  {}

  ObjPtr accept(ExprVisitor& visitor) const override {
    return visitor.visitVariable(*this);
  }
};

};
