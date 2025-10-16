#pragma once
#include "types.hpp"
#include "Expr.hpp"
#include "Stmt.hpp"
#include "Token.h"
#include "Utils.h"
#include "Parser.h"
#include  "EnvironmentPool.hpp"

class Interpreter final : public Expr::ExprVisitor, public Stmt::StmtVisitor {
  Object evaluate(const Expr::Expr& expr);

  bool isTruthy(const Object& obj) const;

  bool isEqual(const Object& obj1, const Object& obj2) const;

  static void checkNumberOperand(const Token &token, const Object& operand);

  static void checkNumberOperand(const Token &token, const Object& left, const Object& right);

public:
  EnvironmentPool environmentPool;
  std::shared_ptr<EnvironmentHandler> globals;
  std::shared_ptr<EnvironmentHandler> environment;
  bool has_error = false;
  Interpreter();
  ~Interpreter() override;

  Object visitAssign(const Expr::Assign &expr) override;
  Object visitBinary(const Expr::Binary& expr) override;
  Object visitCall(const Expr::Call &expr) override;
  Object visitGrouping(const Expr::Grouping& expr) override;
  Object visitLiteral(const Expr::Literal& expr) override;
  Object visitLogical(const Expr::Logical &expr) override;
  Object visitUnary(const Expr::Unary& expr) override;
  Object visitVariable(const Expr::Variable &expr) override;

  void visitExpression(const Stmt::Expression &stmt) override;
  void visitFunction(const Stmt::Function &stmt) override;
  void visitPrint(const Stmt::Print &stmt) override;
  void visitReturn(const Stmt::Return &stmt) override;
  void visitVar(const Stmt::Var &stmt) override;
  void visitWhile(const Stmt::While &stmt) override;
  void visitBlock(const Stmt::Block &stmt) override;
  void visitIf(const Stmt::If &stmt) override;

  void execute(const Stmt::Stmt& stmt);
  void executeBlock(const std::vector<StmtPtr> &stmts, std::shared_ptr<EnvironmentHandler> block_environment);
  void interpret(const std::vector<StmtPtr> &expr);
};