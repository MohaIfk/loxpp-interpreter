#pragma once
#include "types.hpp"
#include "Expr.hpp"
#include "Stmt.hpp"
#include "Token.h"
#include  "Utils.h"
#include "Parser.h"
#include  "EnvironmentPool.hpp"

class Interpreter final : public Expr::ExprVisitor, public Stmt::StmtVisitor {
  ObjPtr evaluate(const Expr::Expr& expr);

  std::string getObjType(const ObjPtr& obj);

  bool isTruthy(const ObjPtr& obj) const;

  bool isEqual(const ObjPtr& obj1, const ObjPtr& obj2) const;

  static void checkNumberOperand(const Token &token, const ObjPtr& operand);

  static void checkNumberOperand(const Token &token, const ObjPtr& left, const ObjPtr& right);

public:
  EnvironmentPool environmentPool;
  std::shared_ptr<EnvironmentHandler> globals;
  std::shared_ptr<EnvironmentHandler> environment;
  std::unordered_map<const Expr::Expr*, unsigned int> locals;
  bool has_error = false;
  Interpreter();
  ~Interpreter() override;

  ObjPtr visitAssign(const Expr::Assign &expr) override;
  ObjPtr visitBinary(const Expr::Binary& expr) override;
  ObjPtr visitCall(const Expr::Call &expr) override;
  ObjPtr visitGet(const Expr::Get &expr) override;
  ObjPtr visitGrouping(const Expr::Grouping& expr) override;
  ObjPtr visitLiteral(const Expr::Literal& expr) override;
  ObjPtr visitLogical(const Expr::Logical &expr) override;
  ObjPtr visitSet(const Expr::Set &expr) override;
  ObjPtr visitSuper(const Expr::Super &expr) override;
  ObjPtr visitThis(const Expr::This &expr) override;
  ObjPtr visitUnary(const Expr::Unary& expr) override;
  ObjPtr visitVariable(const Expr::Variable &expr) override;

  void visitExpression(const Stmt::Expression &stmt) override;
  void visitFunction(const Stmt::Function &stmt) override;
  void visitClass(const Stmt::Class &stmt) override;
  void visitPrint(const Stmt::Print &stmt) override;
  void visitReturn(const Stmt::Return &stmt) override;
  void visitVar(const Stmt::Var &stmt) override;
  void visitWhile(const Stmt::While &stmt) override;
  void visitBlock(const Stmt::Block &stmt) override;
  void visitIf(const Stmt::If &stmt) override;

  void execute(const Stmt::Stmt& stmt);
  void executeBlock(const std::vector<StmtPtr> &stmts, std::shared_ptr<EnvironmentHandler> block_environment);
  void interpret(const std::shared_ptr<std::vector<StmtPtr>> &expr);

  void resolve(const Expr::Expr& expr, unsigned int depth);
  ObjPtr lookUpVariable(const Token &name, const Expr::Expr &expr);
};