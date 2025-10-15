#pragma once
#include "Token.h"

#include "Expr.hpp"


namespace Stmt {

// Forward declarations
struct Expression;
struct Print;
struct Var;
struct Variable;

struct StmtVisitor {
  virtual void visitExpression(const Expression& stmt) = 0;
  virtual void visitPrint(const Print& stmt) = 0;
  virtual void visitVar(const Var& stmt) = 0;
  virtual void visitVariable(const Variable& stmt) = 0;
  virtual ~StmtVisitor() = default;
};

struct Stmt {
  virtual ~Stmt() = default;

  virtual void accept(StmtVisitor& visitor) const = 0;
};

struct Expression : Stmt {
  std::unique_ptr<Expr::Expr> expression;

  explicit Expression(std::unique_ptr<Expr::Expr> expression) : expression(std::move(expression))  {}

  void accept(StmtVisitor& visitor) const override {
    return visitor.visitExpression(*this);
  }
};

struct Print : Stmt {
  std::unique_ptr<Expr::Expr> expression;

  explicit Print(std::unique_ptr<Expr::Expr> expression) : expression(std::move(expression))  {}

  void accept(StmtVisitor& visitor) const override {
    return visitor.visitPrint(*this);
  }
};

struct Var : Stmt {
  Token name;
  std::unique_ptr<Expr::Expr> initializer;

  explicit Var(Token name, std::unique_ptr<Expr::Expr> initializer) : name(name),  initializer(std::move(initializer))  {}

  void accept(StmtVisitor& visitor) const override {
    return visitor.visitVar(*this);
  }
};

struct Variable : Stmt {
  Token name;

  explicit Variable(Token name) : name(name)  {}

  void accept(StmtVisitor& visitor) const override {
    return visitor.visitVariable(*this);
  }
};

};
