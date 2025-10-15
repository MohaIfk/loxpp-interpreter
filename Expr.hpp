#include <vector>
#include "Token.h"


namespace Expr {

// Forward declarations
struct Binary;
struct Grouping;
struct Literal;
struct Unary;

template<typename R>
struct ExprVisitor {
  virtual R visitBinary(const Binary& expr) = 0;
  virtual R visitGrouping(const Grouping& expr) = 0;
  virtual R visitLiteral(const Literal& expr) = 0;
  virtual R visitUnary(const Unary& expr) = 0;
  virtual ~ExprVisitor() = default;
};

struct Expr {
  virtual ~Expr() = default;

  template<typename R>
  R accept(ExprVisitor<R>& visitor) const {
    throw std::runtime_error("accept() Not implemented");
  }
};

struct Binary : Expr {
  std::unique_ptr<Expr> left;
  Token _operator;
  std::unique_ptr<Expr> right;

  explicit Binary(std::unique_ptr<Expr> left, Token _operator, std::unique_ptr<Expr> right) : left(std::move(left)),  _operator(_operator),  right(std::move(right))  {}

  template<typename R>
  R accept(ExprVisitor<R>& visitor) const {
    return visitor.visitBinary(*this);
  }
};

struct Grouping : Expr {
  std::unique_ptr<Expr> expression;

  explicit Grouping(std::unique_ptr<Expr> expression) : expression(std::move(expression))  {}

  template<typename R>
  R accept(ExprVisitor<R>& visitor) const {
    return visitor.visitGrouping(*this);
  }
};

struct Literal : Expr {
  Object value;

  explicit Literal(Object value) : value(value)  {}

  template<typename R>
  R accept(ExprVisitor<R>& visitor) const {
    return visitor.visitLiteral(*this);
  }
};

struct Unary : Expr {
  Token _operator;
  std::unique_ptr<Expr> right;

  explicit Unary(Token _operator, std::unique_ptr<Expr> right) : _operator(_operator),  right(std::move(right))  {}

  template<typename R>
  R accept(ExprVisitor<R>& visitor) const {
    return visitor.visitUnary(*this);
  }
};

};
