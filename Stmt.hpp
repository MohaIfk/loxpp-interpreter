#pragma once
#include "types.hpp"
#include "Token.h"


namespace Stmt {

// Forward declarations
struct Block;
struct Function;
struct Class;
struct Expression;
struct If;
struct Print;
struct Return;
struct Var;
struct While;

struct StmtVisitor {
  virtual void visitBlock(const Block& stmt) = 0;
  virtual void visitFunction(const Function& stmt) = 0;
  virtual void visitClass(const Class& stmt) = 0;
  virtual void visitExpression(const Expression& stmt) = 0;
  virtual void visitIf(const If& stmt) = 0;
  virtual void visitPrint(const Print& stmt) = 0;
  virtual void visitReturn(const Return& stmt) = 0;
  virtual void visitVar(const Var& stmt) = 0;
  virtual void visitWhile(const While& stmt) = 0;
  virtual ~StmtVisitor() = default;
};

struct Stmt {
  virtual ~Stmt() = default;

  virtual void accept(StmtVisitor& visitor) const = 0;
};

struct Block : Stmt {
  std::unique_ptr<std::vector<std::unique_ptr<Stmt>>> statements;

  explicit Block(std::unique_ptr<std::vector<std::unique_ptr<Stmt>>> statements) : statements(std::move(statements))  {}

  void accept(StmtVisitor& visitor) const override {
    return visitor.visitBlock(*this);
  }
};

struct Function : Stmt {
  Token name;
  std::vector<Token> params;
  std::unique_ptr<std::vector<std::unique_ptr<Stmt>>> body;
  bool is_static;

  explicit Function(Token name, std::vector<Token> params, std::unique_ptr<std::vector<std::unique_ptr<Stmt>>> body, bool is_static) : name(name),  params(params),  body(std::move(body)),  is_static(is_static)  {}

  void accept(StmtVisitor& visitor) const override {
    return visitor.visitFunction(*this);
  }
};

struct Class : Stmt {
  Token name;
  std::unique_ptr<Expr::Variable> superclass;
  std::unique_ptr<std::vector<std::unique_ptr<Function>>> methods;

  explicit Class(Token name, std::unique_ptr<Expr::Variable> superclass, std::unique_ptr<std::vector<std::unique_ptr<Function>>> methods) : name(name),  superclass(std::move(superclass)),  methods(std::move(methods))  {}

  void accept(StmtVisitor& visitor) const override {
    return visitor.visitClass(*this);
  }
};

struct Expression : Stmt {
  std::unique_ptr<Expr::Expr> expression;

  explicit Expression(std::unique_ptr<Expr::Expr> expression) : expression(std::move(expression))  {}

  void accept(StmtVisitor& visitor) const override {
    return visitor.visitExpression(*this);
  }
};

struct If : Stmt {
  std::unique_ptr<Expr::Expr> condition;
  std::unique_ptr<Stmt> thenBranch;
  std::unique_ptr<Stmt> elseBranch;

  explicit If(std::unique_ptr<Expr::Expr> condition, std::unique_ptr<Stmt> thenBranch, std::unique_ptr<Stmt> elseBranch) : condition(std::move(condition)),  thenBranch(std::move(thenBranch)),  elseBranch(std::move(elseBranch))  {}

  void accept(StmtVisitor& visitor) const override {
    return visitor.visitIf(*this);
  }
};

struct Print : Stmt {
  std::unique_ptr<Expr::Expr> expression;

  explicit Print(std::unique_ptr<Expr::Expr> expression) : expression(std::move(expression))  {}

  void accept(StmtVisitor& visitor) const override {
    return visitor.visitPrint(*this);
  }
};

struct Return : Stmt {
  Token keyword;
  std::unique_ptr<Expr::Expr> value;

  explicit Return(Token keyword, std::unique_ptr<Expr::Expr> value) : keyword(keyword),  value(std::move(value))  {}

  void accept(StmtVisitor& visitor) const override {
    return visitor.visitReturn(*this);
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

struct While : Stmt {
  std::unique_ptr<Expr::Expr> condition;
  std::unique_ptr<Stmt> body;

  explicit While(std::unique_ptr<Expr::Expr> condition, std::unique_ptr<Stmt> body) : condition(std::move(condition)),  body(std::move(body))  {}

  void accept(StmtVisitor& visitor) const override {
    return visitor.visitWhile(*this);
  }
};

};
