#pragma once
#include "Expr.hpp"
#include "Stmt.hpp"

class Interpreter;

class Resolver : public Expr::ExprVisitor, public Stmt::StmtVisitor {
  Interpreter* interpreter_;
  std::vector<std::unordered_map<std::string, bool>> scopes;
  enum class FunctionType : std::uint8_t {
    NONE,
    FUNCTION,
    INITIALIZER,
    METHOD,
    STATIC_METHOD
  };
  FunctionType currentFunction = FunctionType::NONE;
  enum class ClassType : std::uint8_t {
    NONE,
    CLASS,
    SUBCLASS
  };

  ClassType currentClass = ClassType::NONE;
public:

  bool has_error = false;
  explicit Resolver(Interpreter* interpreter) : interpreter_(interpreter) {}

  void beginScope();
  void endScope();
  void declare(const Token &token);
  void define(const Token &token);

  ObjPtr visitVariable(const Expr::Variable &expr) override;
  ObjPtr visitAssign(const Expr::Assign &expr) override;
  ObjPtr visitBinary(const Expr::Binary &expr) override;
  ObjPtr visitCall(const Expr::Call &expr) override;
  ObjPtr visitGet(const Expr::Get &expr) override;
  ObjPtr visitGrouping(const Expr::Grouping &expr) override;
  ObjPtr visitLiteral(const Expr::Literal &expr) override;
  ObjPtr visitLogical(const Expr::Logical &expr) override;
  ObjPtr visitSet(const Expr::Set &expr) override;
  ObjPtr visitSuper(const Expr::Super &expr) override;
  ObjPtr visitThis(const Expr::This &expr) override;
  ObjPtr visitUnary(const Expr::Unary &expr) override;

  void visitBlock(const Stmt::Block &stmt) override;
  void visitVar(const Stmt::Var &stmt) override;
  void visitFunction(const Stmt::Function &stmt) override;
  void visitClass(const Stmt::Class &stmt) override;
  void visitExpression(const Stmt::Expression &stmt) override;
  void visitIf(const Stmt::If &stmt) override;
  void visitPrint(const Stmt::Print &stmt) override;
  void visitReturn(const Stmt::Return &stmt) override;
  void visitWhile(const Stmt::While &stmt) override;

  void resolveLocal(const Expr::Expr &expr, const Token &name) const;
  void resolveFunction(const Stmt::Function &stmt, FunctionType type);
  void resolve(const std::vector<std::unique_ptr<Stmt::Stmt>> &statements);
  void resolve(const std::shared_ptr<std::vector<std::unique_ptr<Stmt::Stmt>>> &statements);
  void resolve(const Stmt::Stmt &stmt);
  void resolve(const Expr::Expr &expr);
};
